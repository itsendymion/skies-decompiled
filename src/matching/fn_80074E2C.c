typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    void *data;
    void *present;
} Resource;
typedef struct {
    char p[0x20];
    Resource *resource;
} Asset;
typedef struct {
    void *other;
    Asset *asset;
} Container;
typedef struct {
    char p[8];
    Container *container;
    char q[0x20];
    void *records;
    char r[0xc];
    u32 flags;
} Handle;
typedef struct {
    void *model;
    int other;
    Resource resource;
} Entry;
typedef struct {
    void *model;
    int unknown04;
    Resource *resource;
    int unknown0C;
    Handle *handle;
    s16 count, id;
    char p[0x1c];
    float x, y, z;
    void *loaded;
    int unknown44;
    Resource *secondary;
} Output;
extern void *memset(void *, int, u32);
extern s16 battle_resource_node_find_or_load_empty(void *, void *, Handle **);
extern void battle_model_record_first_chunk_item(Container *, Entry **, int);
extern void battle_tree_count_nodes(void *, s16 *);
extern void *texture_cache_register_list(Resource *);
extern void battle_name_flag_ma0_or_cr(void *, void *);
extern void ninja_records_allocate_from_object(void *, void **);
extern const float lbl_80348A68;
Handle *battle_model_reference_fill(void *path, void *name, Output *out, s16 id, u8 mode) {
    Handle *handle;
    Entry *entry;
    s16 result;
    memset(out, 0, 0x4c);
    out->id = id;
    out->x = lbl_80348A68;
    out->y = lbl_80348A68;
    out->z = lbl_80348A68;
    result = battle_resource_node_find_or_load_empty(path, name, &handle);
    if (result != 0) {
        out->handle = handle;
        out->id = id;
    } else
        return 0;
    battle_model_record_first_chunk_item(handle->container, &entry, id);
    if (entry) {
        out->model = entry->model;
        out->resource = &entry->resource;
        battle_tree_count_nodes(out->model, &out->count);
    }
    if (out->resource) {
        Asset *asset = handle->container->asset;
        if (mode == 3) {
            if (asset->resource->present)
                out->secondary = asset->resource;
        } else if (entry && asset->resource->present)
            out->resource = asset->resource;
        else if (!entry && asset->resource->present)
            out->resource = asset->resource;
        else if (!entry)
            return 0;
    }
    if (result == 1) {
        if (out->resource) {
            if (out->resource->data) {
                if (!(handle->flags & 0x20000000))
                    out->loaded = texture_cache_register_list(out->resource);
            } else
                out->resource = 0;
        }
        if (out->model) {
            battle_name_flag_ma0_or_cr(name, out->model);
            ninja_records_allocate_from_object(out->model, &handle->records);
            if (out->secondary && !(handle->flags & 0x20000000))
                texture_cache_register_list(out->secondary);
        }
    } else if (out->model && handle->records == 0)
        ninja_records_allocate_from_object(out->model, &handle->records);
    return handle;
}

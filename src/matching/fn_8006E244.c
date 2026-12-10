typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8006E244Node Fn8006E244Node;

typedef struct Fn8006E244Texture {
    u8 pad_00[8];
    void *handle_08;
} Fn8006E244Texture;

typedef struct Fn8006E244Child {
    void *cursor_00;
    Fn8006E244Texture *texture_04;
} Fn8006E244Child;

typedef struct Fn8006E244Resource {
    void *handle_00;
} Fn8006E244Resource;

typedef struct Fn8006E244Record {
    u8 pad_00[0x14];
    Fn8006E244Child *child_14;
    u8 pad_18[8];
    Fn8006E244Resource *resource_20;
    u8 pad_24[0x44];
} Fn8006E244Record;

typedef struct Fn8006E244Model {
    u32 count_00;
    Fn8006E244Record *records_04;
} Fn8006E244Model;

struct Fn8006E244Node {
    u32 identifier_00;
    s16 state_04;
    u16 field_06;
    Fn8006E244Model *model_08;
    char name_0C[0x28];
    Fn8006E244Node *previous_34;
    Fn8006E244Node *next_38;
    u32 flags_3C;
    u8 pad_40[4];
};

/* Mode 0 source: a keyed resource entry. */
typedef struct Fn8006E244KeyedEntry {
    s32 key_00;
    void *data_04;
    u32 size_08;
} Fn8006E244KeyedEntry;

/* Mode 1 source: a named resource entry. */
typedef struct Fn8006E244NamedEntry {
    char name_00[0x18];
    u32 size_18;
    void *data_1C;
} Fn8006E244NamedEntry;

extern Fn8006E244Node *battle_loaded_resources;

extern void battle_resource_id_format_name(s32 identifier, char *destination);
extern char *fn_8025F120(char *dst, const char *src);
extern s32 fn_8025EF88(const char *left, const char *right);
extern void *arena_allocate_tracked(u32 size);
extern void *memcpy(void *destination, const void *source, u32 length);
extern void *memset(void *destination, s32 value, u32 length);
extern Fn8006E244Model *model_load_register_textures(void *payload);
extern void battle_model_skip_chunk_headers(Fn8006E244Node *node);
extern void texture_cache_register_list(void *resource);

/* Returns a heap copy of the resource data. */
static inline void *copy_payload(void *data, u32 size)
{
    void *payload = arena_allocate_tracked(size);

    memcpy(payload, data, size);
    return payload;
}

/*
 * Loads the model into the node and registers its textures. Mode 0 copies the
 * data first; mode 1 uses it in place. Like retail, the cursor and resource
 * checks read record 0 on every pass and `texture` keeps its previous value
 * (uninitialised on the first pass) when record 0 has no cursor.
 */
static inline void attach_model(Fn8006E244Node *node, s8 mode, void *data, u32 size,
                                const char *name)
{
    void *payload;
    Fn8006E244Texture *texture;
    u16 i;
    Fn8006E244Model *model;
    u32 index;

    payload = mode != 0 ? data : copy_payload(data, size);
    node->model_08 = model_load_register_textures(payload);
    battle_model_skip_chunk_headers(node);
    fn_8025F120(node->name_0C, name);
    node->state_04 = 0;
    model = node->model_08;
    i = 0;
    while ((index = i) < model->count_00) {
        if (model->records_04->child_14->cursor_00 != 0) {
            texture = model->records_04[index].child_14->texture_04;
        }
        if (model->records_04->resource_20 != 0 && model->records_04->resource_20->handle_00 != 0) {
            texture_cache_register_list(model->records_04->resource_20);
        }
        if (texture != 0 && texture->handle_08 != 0) {
            texture_cache_register_list(&texture->handle_08);
        }
        i++;
    }
    node->flags_3C |= 0x20000000u;
}

/* Loads a resource model from a keyed (mode 0) or named (mode 1) entry into the
 * resource node list, unless a node with that name already exists. */
void battle_archive_load_entry_model(void *source, s8 mode)
{
    Fn8006E244Node *node;
    u32 size;
    u16 i;
    Fn8006E244Model *model;
    void *data;
    char name[0x20];

    switch (mode) {
    case 0: {
        Fn8006E244KeyedEntry *keyed = source;

        size = keyed->size_08;
        data = keyed->data_04;
        battle_resource_id_format_name(keyed->key_00, name);
        break;
    }
    case 1: {
        Fn8006E244NamedEntry *named = source;

        size = named->size_18;
        data = named->data_1C;
        fn_8025F120(name, named->name_00);
        break;
    }
    }

    node = battle_loaded_resources;
    if (node->model_08 == 0) {
        attach_model(node, mode, data, size, name);
        return;
    }

    for (;;) {
        if (node->model_08 != 0 && fn_8025EF88(name, node->name_0C) == 0) {
            return;
        }
        if (node->next_38 == 0) {
            break;
        }
        node = node->next_38;
    }

    /* No node has this name: append a new node and load the model into it. */
    {
        Fn8006E244Node *fresh;
        void *payload;
        Fn8006E244Texture *texture;
        u32 index;

        node->next_38 = arena_allocate_tracked(sizeof(Fn8006E244Node));
        fresh = node->next_38;
        memset(fresh, 0, sizeof(Fn8006E244Node));
        fresh->previous_34 = node;
        payload = mode != 0 ? data : copy_payload(data, size);
        fresh->model_08 = model_load_register_textures(payload);
        battle_model_skip_chunk_headers(fresh);
        fn_8025F120(fresh->name_0C, name);
        fresh->state_04 = i = 0;
        model = fresh->model_08;
        while ((index = i) < model->count_00) {
            Fn8006E244Record *records = model->records_04;

            if (records->child_14->cursor_00 != 0) {
                texture = records[index].child_14->texture_04;
            }
            if (records->resource_20 != 0 && records->resource_20->handle_00 != 0) {
                texture_cache_register_list(records->resource_20);
            }
            if (texture != 0 && texture->handle_08 != 0) {
                texture_cache_register_list(&texture->handle_08);
            }
            i++;
        }
        fresh->flags_3C |= 0x20000000u;
    }
}

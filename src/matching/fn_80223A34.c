typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct GroundResourceSetLinksCollisionResource {
    u8 pad_00[0x6C];
    s16 links_6C[0x10];
    s16 link_count_8C;
    u16 selector_8E;
} GroundResourceSetLinksCollisionResource;

typedef struct GroundResourceSetLinksCollisionPoolEntry {
    GroundResourceSetLinksCollisionResource *resources_00;
    u8 pad_04[4];
    u16 selector_08;
    s16 count_0A;
    u8 pad_0C[4];
} GroundResourceSetLinksCollisionPoolEntry;

typedef struct GroundResourceSetLinksCollisionSpec {
    u16 selector_00;
    s16 link_count_02;
    u16 links_04[1];
} GroundResourceSetLinksCollisionSpec;

extern s16 collision_pool_count;
extern GroundResourceSetLinksCollisionPoolEntry *collision_pool_table;

extern s16 collision_pool_find(GroundResourceSetLinksCollisionPoolEntry *entries, s32 count, u32 selector);
extern void debug_print_compiled_out(char *format, ...);

static inline s16 fn_80223A34_find_ground(GroundResourceSetLinksCollisionResource *resource, s32 count, GroundResourceSetLinksCollisionSpec *spec)
{
    s32 slot;
    u16 ground;

    ground = spec->selector_00;
    for (slot = 0; slot < count; resource++, slot++) {
        if (resource->selector_8E == ground) {
            return slot;
        }
    }
    return -1;
}

static inline s16 fn_80223A34_find_link(GroundResourceSetLinksCollisionResource *resource, s32 count, GroundResourceSetLinksCollisionSpec *spec, s32 index)
{
    u16 link;
    s32 slot;

    link = spec->links_04[index];
    for (slot = 0; slot < count; resource++, slot++) {
        if (resource->selector_8E == link) {
            return slot;
        }
    }
    return -1;
}

GroundResourceSetLinksCollisionResource *ground_resource_set_links(u32 pool_selector, GroundResourceSetLinksCollisionSpec *spec)
{
    GroundResourceSetLinksCollisionPoolEntry *entry;
    s32 i;
    GroundResourceSetLinksCollisionResource *resource;
    s32 slot;
    s16 link;

    slot = collision_pool_find(collision_pool_table, collision_pool_count, pool_selector);
    if (slot < 0) {
        return 0;
    }
    entry = &collision_pool_table[slot];
    slot = fn_80223A34_find_ground(entry->resources_00, entry->count_0A, spec);
    if (slot < 0) {
        debug_print_compiled_out("False Ground No:%d");
        return 0;
    }
    resource = &entry->resources_00[slot];
    for (i = 0; i < spec->link_count_02; i++) {
        link = fn_80223A34_find_link(entry->resources_00, entry->count_0A, spec, i);
        resource->links_6C[i] = link;
        if (link < 0) {
            debug_print_compiled_out("False GrdLink (%d:%d)", spec->selector_00, spec->links_04[i]);
        }
    }
    resource->link_count_8C = spec->link_count_02;
    return resource;
}

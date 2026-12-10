typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct EffectRecord {
    s16 count;
    s16 kind;
} EffectRecord;

typedef struct EffectResource {
    void *payload;
    s32 kind;
} EffectResource;

extern void *arena_allocate_tracked(s32 size);
extern s32 route_path_build_from_curve(void *resource, EffectRecord *record, s32 arg1);
extern void arena_free_list0_clone(void *resource);

EffectResource *route_path_build_from_curve_record(EffectRecord *record, s32 arg1) {
    EffectResource *resource;
    s16 kind;

    kind = record->kind;
    if (kind < 3 || record->count < 3) {
        return 0;
    }

    resource = arena_allocate_tracked(kind * 0x50 + 8);
    if (resource == 0) {
        return 0;
    }

    resource->payload = (u8 *)resource + 8;
    resource->kind = kind;
    if (route_path_build_from_curve(resource, record, arg1) == 0) {
        arena_free_list0_clone(resource);
        resource = 0;
    }

    return resource;
}

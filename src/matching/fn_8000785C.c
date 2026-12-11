typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct TextureListLoadFromMemoryUnkEntry {
    void* field_0;
    u32 field_4;
    void* field_8;
} TextureListLoadFromMemoryUnkEntry;

typedef struct TextureListLoadFromMemoryUnk {
    TextureListLoadFromMemoryUnkEntry* entries;
    u32 count;
} TextureListLoadFromMemoryUnk;

typedef struct TextureListLoadFromMemoryUnkResource {
    void* field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
} TextureListLoadFromMemoryUnkResource;

typedef struct TextureListLoadFromMemoryUnkInfo {
    u32 field_0;
    u16 field_4;
    u16 field_6;
} TextureListLoadFromMemoryUnkInfo;

extern void render_texture_clear_error(TextureListLoadFromMemoryUnk* arg0);
extern s32 render_texture_resolve_shared_entry(TextureListLoadFromMemoryUnk* arg0, u32 arg1, void** arg2, u32* arg3);
extern void* render_texture_walk_to_header(TextureListLoadFromMemoryUnkInfo* arg0, void** arg1, void* arg2);
extern s32 render_texture_bind_record_to_entry(TextureListLoadFromMemoryUnk* arg0, u32 arg1, void* arg2, u32 arg3, TextureListLoadFromMemoryUnkInfo* arg4, void** arg5);
extern s32 render_texture_copy_texels_to_slot(void* arg0, void* arg1);
extern void render_texture_release_record_by_index(void* arg0);

/* Resource type-1 handler (via texture_list_handlers): validates an in-memory
   'GCIX' image, creates its cache entry and binds the image to it. */
s32 texture_list_load_from_memory(TextureListLoadFromMemoryUnk* arg0, u32 arg1) {
    void* local14;
    void* local10;
    u32 localC;
    TextureListLoadFromMemoryUnkInfo local18;
    void* local8;
    u32 offset;
    void* parsed;
    u32 magic;
    s32 result;

    render_texture_clear_error(arg0);
    result = render_texture_resolve_shared_entry(arg0, arg1, &local10, &localC);
    if (result != 0) {
        return result;
    }

    offset = arg1 * sizeof(TextureListLoadFromMemoryUnkEntry);
    parsed = render_texture_walk_to_header(&local18, &local14, *(void**)((u32)arg0->entries + offset));
    if (parsed == 0) {
        parsed = render_texture_walk_to_header(&local18, &local14, (*(TextureListLoadFromMemoryUnkResource**)((u32)arg0->entries + offset))->field_0);
        if (parsed == 0) {
            TextureListLoadFromMemoryUnkResource* resource = *(TextureListLoadFromMemoryUnkResource**)((u32)arg0->entries + offset);
            local18.field_4 = resource->field_10;
            local18.field_6 = resource->field_14;
            local18.field_0 = resource->field_4;
            /* Retail bug: `magic` is left unassigned on this path. */
            parsed = resource->field_0;
        } else {
            magic = *(u32*)((*(TextureListLoadFromMemoryUnkResource**)((u32)arg0->entries + offset))->field_0);
        }
    } else {
        magic = (u32)(*(TextureListLoadFromMemoryUnkResource**)((u32)arg0->entries + offset))->field_0;
    }

    /* 'GCIX' */
    if (magic != 0x47434958) {
        goto fail_magic;
    }

    if (local10 != (void*)-1) {
        local14 = local10;
    }

    result = render_texture_bind_record_to_entry(arg0, arg1, local14, localC, &local18, &local8);
    if (result != 0) {
        return result;
    }

    result = render_texture_copy_texels_to_slot(local8, parsed);
    if (result >= 0) {
        goto success;
    }

    render_texture_release_record_by_index(local8);
    return -1;

fail_magic:
    return -1;

success:
    return 1;
}

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct TextureListLoadDescriptorUnkEntry {
    void* field_0;
    u32 field_4;
    void* field_8;
} TextureListLoadDescriptorUnkEntry;

typedef struct TextureListLoadDescriptorUnk {
    TextureListLoadDescriptorUnkEntry* entries;
    u32 count;
} TextureListLoadDescriptorUnk;

typedef struct TextureListLoadDescriptorUnkResource {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
} TextureListLoadDescriptorUnkResource;

typedef struct TextureListLoadDescriptorUnkInfo {
    u32 field_0;
    u16 field_4;
    u16 field_6;
} TextureListLoadDescriptorUnkInfo;

extern s32 texture_cache_error[];

extern void render_texture_clear_error(TextureListLoadDescriptorUnk* arg0);
extern s32 render_texture_resolve_shared_entry(TextureListLoadDescriptorUnk* arg0, u32 arg1, void** arg2, u32* arg3);
extern s32 render_texture_bind_record_to_entry(TextureListLoadDescriptorUnk* arg0, u32 arg1, void* arg2, u32 arg3, TextureListLoadDescriptorUnkInfo* arg4, void** arg5);

/* Resource type-2 handler (via texture_list_handlers): creates the entry's cache
   record from its resource descriptor. Returns 1, or -1 after clearing
   the entry's loaded state. */
s32 texture_list_load_descriptor(TextureListLoadDescriptorUnk* arg0, u32 arg1) {
    void* local10;
    u32 localC;
    TextureListLoadDescriptorUnkInfo local14;
    void* local8;
    TextureListLoadDescriptorUnkEntry* entries;
    TextureListLoadDescriptorUnkResource* resource;
    void* value;
    s32 result;

    render_texture_clear_error(arg0);
    result = render_texture_resolve_shared_entry(arg0, arg1, &local10, &localC);
    if (result != 0) {
        return result;
    }

    entries = arg0->entries;
    resource = entries[arg1].field_0;
    local14.field_4 = resource->field_10;
    local14.field_6 = resource->field_14;
    local14.field_0 = resource->field_4;
    value = entries[arg1].field_8;
    if (local10 != (void*)-1) {
        value = local10;
    }

    result = render_texture_bind_record_to_entry(arg0, arg1, value, localC, &local14, &local8);
    if (result >= 0) {
        /* Retail writes status 6 on the success path. */
        texture_cache_error[2] = 6;
        return 1;
    }

    /* Clears flag 0x00200000. */
    arg0->entries[arg1].field_4 &= 0xFFDFFFFF;
    arg0->entries[arg1].field_8 = 0;
    return -1;
}

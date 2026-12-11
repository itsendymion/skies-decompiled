typedef signed int s32;
typedef unsigned int u32;

typedef struct TextureListLoadByKeyUnkEntry {
    void* field_0;
    u32 field_4;
    void* field_8;
} TextureListLoadByKeyUnkEntry;

typedef struct TextureListLoadByKeyUnk {
    TextureListLoadByKeyUnkEntry* entries;
    u32 count;
} TextureListLoadByKeyUnk;

typedef struct TextureListLoadByKeyUnkNode {
    void* field_0;
    u32 field_4;
    u32 field_8;
    struct TextureListLoadByKeyUnkNode* field_C;
} TextureListLoadByKeyUnkNode;

extern u32 render_texture_live_count;

extern void render_texture_clear_error(TextureListLoadByKeyUnk* arg0);
extern s32 render_texture_resolve_shared_entry(TextureListLoadByKeyUnk* arg0, u32 arg1, void** arg2, u32* arg3);
extern s32 render_texture_acquire_record(void* arg0, u32 arg1, s32 arg2, s32* arg3);
extern s32 render_texture_take_free_record(TextureListLoadByKeyUnkNode** arg0, TextureListLoadByKeyUnkNode** arg1);
extern s32 render_texture_bind_record_to_entry_wrapper(TextureListLoadByKeyUnk* arg0, u32 arg1, s32 arg2);

/* Resource type-3 handler (via texture_list_handlers): resolves the entry and, when
   render_texture_acquire_record reports 0, allocates and links a cache node pair to the
   entry's source, then records it. */
s32 texture_list_load_by_key(TextureListLoadByKeyUnk* arg0, u32 arg1) {
    void* local18;
    u32 local14;
    s32 local10;
    TextureListLoadByKeyUnkNode* localC;
    TextureListLoadByKeyUnkNode* local8;
    void* value;
    s32 result;

    render_texture_clear_error(arg0);
    result = render_texture_resolve_shared_entry(arg0, arg1, &local18, &local14);
    if (result != 0) {
        return result;
    }

    value = arg0->entries[arg1].field_8;
    /* -1 means no override. */
    if (local18 != (void*)-1) {
        value = local18;
    }

    result = render_texture_acquire_record(value, local14, 0, &local10);
    switch (result) {
        case -1:
            return -1;
        case 0:
            local10 = render_texture_take_free_record(&localC, &local8);
            if (local10 < 0) {
                return -1;
            }
            localC->field_C = local8;
            if (value != (void*)-1) {
                localC->field_C->field_0 = value;
            }
            render_texture_live_count++;
            render_texture_bind_record_to_entry_wrapper(arg0, arg1, local10);
            break;
    }

    return 1;
}

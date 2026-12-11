typedef signed int s32;
typedef unsigned int u32;

typedef struct RenderTextureCopyTexelsToSlotResource {
    u32 field00;
    unsigned char payload[0x14];
    u32 field18;
} RenderTextureCopyTexelsToSlotResource;

typedef struct RenderTextureCopyTexelsToSlotRecord {
    u32 field00;
    u32 field04;
    u32 field08;
    RenderTextureCopyTexelsToSlotResource *resource;
    u32 field10;
    u32 field14;
} RenderTextureCopyTexelsToSlotRecord;

typedef struct RenderTextureCopyTexelsToSlotErrorState {
    u32 field00;
    u32 field04;
    s32 error;
} RenderTextureCopyTexelsToSlotErrorState;

extern RenderTextureCopyTexelsToSlotRecord *texture_record_table;
extern RenderTextureCopyTexelsToSlotErrorState texture_cache_error;
extern s32 render_texture_copy_image_at_offset(void *payload, void *input, s32 zero, u32 value);

s32 render_texture_copy_texels_to_slot(s32 record_index, void *input) {
    RenderTextureCopyTexelsToSlotResource *resource = texture_record_table[record_index].resource;

    if (resource == 0) {
        texture_cache_error.error = 1;
        return -1;
    }

    if (render_texture_copy_image_at_offset(resource->payload, input, 0, resource->field18) != 0) {
        texture_cache_error.error = 8;
        return -1;
    }
    return 1;
}

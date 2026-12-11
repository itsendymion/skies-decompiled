typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RenderTextureUploadPartCache {
    u8 pad_00[0x44];
    void *resource;
} RenderTextureUploadPartCache;

typedef struct RenderTextureUploadPartEntry {
    u8 pad_00[0x08];
    void *container;
} RenderTextureUploadPartEntry;

typedef struct RenderTextureUploadPartResource {
    RenderTextureUploadPartEntry *entries;
} RenderTextureUploadPartResource;

typedef struct RenderTextureUploadPartContainer {
    u8 pad_00[0x0C];
    void *state;
} RenderTextureUploadPartContainer;

typedef struct RenderTextureUploadPartState {
    u8 pad_00[0x1C];
    u32 flags;
} RenderTextureUploadPartState;

typedef struct RenderTextureUploadPartError {
    s32 index;
    s32 field_04;
    s32 error;
} RenderTextureUploadPartError;

extern RenderTextureUploadPartCache render_state_current;
extern RenderTextureUploadPartError texture_cache_error;

extern void render_texture_clear_error(void);
extern s32 render_texture_copy_image_at_offset(void *state, void *source, u32 arg2, u32 arg3);

s32 render_texture_upload_part(s32 index, void *source, u32 arg2, u32 arg3) {
    RenderTextureUploadPartState *state;
    s32 result;

    render_texture_clear_error();
    state = ((RenderTextureUploadPartResource *)render_state_current.resource)->entries[index].container;
    state = ((RenderTextureUploadPartContainer *)state)->state;
    result = render_texture_copy_image_at_offset((u8 *)state + 4, source, arg2, arg3);
    if (result == 0) {
        goto return_one;
    }
    if (result == 7) {
        goto set_error_8;
    }
    if (result >= 7) {
        goto return_minus_one;
    }
    if (result == 4) {
        goto set_error_4;
    }
    goto return_minus_one;

set_error_8:
    texture_cache_error.error = 8;
    goto return_minus_one;

set_error_4:
    texture_cache_error.error = 4;

return_minus_one:
    result = -1;
    goto done;

return_one:
    result = 1;

done:
    if (result < 0) {
        texture_cache_error.index = index;
    }
    return result;
}

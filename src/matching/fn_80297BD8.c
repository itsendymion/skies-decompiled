typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct RenderTextureUploadTexelsCache {
    u8 pad_00[0x44];
    void *resource;
} RenderTextureUploadTexelsCache;

typedef struct RenderTextureUploadTexelsEntry {
    u8 pad_00[0x08];
    void *container;
} RenderTextureUploadTexelsEntry;

typedef struct RenderTextureUploadTexelsResource {
    RenderTextureUploadTexelsEntry *entries;
} RenderTextureUploadTexelsResource;

typedef struct RenderTextureUploadTexelsContainer {
    u8 pad_00[0x0C];
    void *state;
} RenderTextureUploadTexelsContainer;

typedef struct RenderTextureUploadTexelsState {
    u8 pad_00[0x1C];
    u32 flags;
} RenderTextureUploadTexelsState;

typedef struct RenderTextureUploadTexelsError {
    s32 index;
    s32 field_04;
    s32 error;
} RenderTextureUploadTexelsError;

extern RenderTextureUploadTexelsCache render_state_current;
extern RenderTextureUploadTexelsError texture_cache_error;

extern void render_texture_clear_error(void);
extern s32 render_texture_replace_mip_level(void *state, const void *source, s32 divisor);
extern s32 render_texture_copy_whole_image(void *state, void *source);

s32 render_texture_upload_texels(s32 index, void *source, u32 divisor) {
    RenderTextureUploadTexelsState *state;
    s32 result;

    render_texture_clear_error();
    state = ((RenderTextureUploadTexelsResource *)render_state_current.resource)->entries[index].container;
    state = ((RenderTextureUploadTexelsContainer *)state)->state;
    if ((state->flags & 0x80000000U) != 0 && divisor != 0) {
        result = render_texture_replace_mip_level((u8 *)state + 4, source, divisor);
        if (result != 0) {
            texture_cache_error.error = 8;
            result = -1;
            goto done;
        }
    } else {
        result = render_texture_copy_whole_image((u8 *)state + 4, source);
        if (result != 0) {
            texture_cache_error.error = 8;
            result = -1;
            goto done;
        }
    }

    result = 1;
done:
    if (result < 0) {
        texture_cache_error.index = index;
    }
    return result;
}

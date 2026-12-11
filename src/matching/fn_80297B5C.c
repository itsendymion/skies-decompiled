typedef signed int s32;

typedef struct RenderTextureReleaseByKeyEntry {
    unsigned char bytes[24];
} RenderTextureReleaseByKeyEntry;

typedef struct RenderTextureReleaseByKeyStatus {
    s32 field_00;
    void* owner;
    s32 error;
} RenderTextureReleaseByKeyStatus;

extern RenderTextureReleaseByKeyEntry* texture_record_table;
extern RenderTextureReleaseByKeyStatus texture_cache_error;

extern void render_texture_clear_error(void);
extern s32 render_texture_find_record_by_key(void* owner);
extern s32 render_texture_release_record(RenderTextureReleaseByKeyEntry* entry);

s32 render_texture_release_by_key(void* owner)
{
    s32 result;

    render_texture_clear_error();
    result = render_texture_find_record_by_key(owner);
    if (result < 0) {
        texture_cache_error.owner = owner;
        texture_cache_error.error = 1;
        return -1;
    }

    result = render_texture_release_record(&texture_record_table[result]);
    if (result < 0) {
        texture_cache_error.owner = owner;
    }
    return result;
}

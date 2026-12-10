typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn802976F8State {
    u32 type;
    u32 field_04;
    u32 field_08;
    u32 width;
    u32 height;
    u32 offset;
    u32 field_18;
} Fn802976F8State;

typedef struct Fn80297804Texture {
    Fn802976F8State state;
    void *data_1C;
} Fn80297804Texture;

extern s32 render_texture_format_and_size(Fn802976F8State *state, u32 width, u32 height, u32 flags);
extern s32 render_texture_allocate_image(void *heap, u32 size, void **out);
extern s32 render_texture_report_allocation_failure(s32 status);

s32 render_texture_setup_and_allocate(Fn80297804Texture *texture, u32 width, u32 height, u32 flags)
{
    s32 result;
    s32 error;

    error = result = render_texture_format_and_size(&texture->state, width, height, flags);
    if (error != 0) {
        return result;
    }
    result = render_texture_allocate_image(0, texture->state.offset, &texture->data_1C);
    if (result == 3) {
        render_texture_report_allocation_failure(3);
    }
    return result;
}

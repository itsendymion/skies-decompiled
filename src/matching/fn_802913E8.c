typedef int s32;
typedef unsigned int u32;

extern s32 sprite_rect_one_colour;
extern u32 sprite_rect_colour;

void render_texture_bind_current_list(s32 value, s32 sentinel);

void sprite_rect_bind_texture_and_colour(s32 value, u32 sentinel) {
    render_texture_bind_current_list(value, sentinel);
    sprite_rect_colour = __rlwinm(sentinel, 8, 0, 31);
    sprite_rect_one_colour = 1;
}

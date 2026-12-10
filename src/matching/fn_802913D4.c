typedef int s32;
typedef unsigned int u32;

extern s32 sprite_rect_one_colour;
extern u32 sprite_rect_colour;

/* Records an 8-bit-rotated value and raises the mode flag, like the tail of
   sprite_rect_bind_texture_and_colour. */
void sprite_rect_set_colour(u32 value) {
    sprite_rect_colour = __rlwinm(value, 8, 0, 31);
    sprite_rect_one_colour = 1;
}

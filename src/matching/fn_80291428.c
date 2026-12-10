typedef int s32;

extern s32 sprite_rect_blend;

void view_load_screen_projection(void);

void sprite_rect_begin(s32 value) {
    view_load_screen_projection();
    sprite_rect_blend = value;
}

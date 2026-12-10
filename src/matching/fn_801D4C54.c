extern const float lbl_8034BDC0;
extern char default_texture_list;

extern void sprite_group_draw_quads_state(void *arg0, void *arg1, void *arg2, void *arg3,
                         void *arg4, float value0, float value1, float value2,
                         float value3, float value4, float value5, float value6);

void sprite_group_draw_quads_state_default(void *arg0, void *arg1, void *arg2, void *arg3,
                 float value0, float value1, float value2, float value3)
{
    sprite_group_draw_quads_state(arg0, arg1, arg2, &default_texture_list, arg3,
                lbl_8034BDC0, lbl_8034BDC0, value0, value1, value2, value3,
                value0);
}

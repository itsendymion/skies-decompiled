typedef unsigned char u8;
typedef unsigned int u32;

extern const float lbl_8034BDC0;
extern u8 default_texture_list;

extern void sprite_group_draw_quads_state2(void *list, u32 state_flags, u32 mode, void *resource,
                        u32 flags, float value0, float value1, float depth,
                        float auxiliary, float rgb, float alpha, float value6);

void sprite_group_draw_quads_state2_default(void *list, u32 state_flags, u32 mode, u32 flags,
                 float depth, float auxiliary, float rgb, float alpha) {
    sprite_group_draw_quads_state2(list, state_flags, mode, &default_texture_list, flags,
                 lbl_8034BDC0, lbl_8034BDC0, depth, auxiliary, rgb, alpha,
                 depth);
}

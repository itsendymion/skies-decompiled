typedef signed int s32;
typedef float f32;

typedef struct PlayerObjectDrawWithFollowerObject {
    char pad_000[0x190];
    f32 field_190;
    char pad_194[0x19C - 0x194];
    s32 field_19c;
    char pad_1A0[0x1A8 - 0x1A0];
    f32 field_1a8;
} PlayerObjectDrawWithFollowerObject;

extern s32 object_draw_cull_off;
extern s32 player_input_diverted;
extern s32 player_climbing_flag;
extern const f32 lbl_80349E18;

extern void follower_place_beside_ship(PlayerObjectDrawWithFollowerObject *);
extern void route_object_draw_blended(PlayerObjectDrawWithFollowerObject *);
extern void route_object_draw_with_textures(PlayerObjectDrawWithFollowerObject *);

void player_object_draw_with_follower(PlayerObjectDrawWithFollowerObject *arg0) {
    s32 saved;
    f32 field_1a8;
    f32 field_190;

    follower_place_beside_ship(arg0);
    saved = object_draw_cull_off;
    object_draw_cull_off = 1;
    field_190 = arg0->field_190;
    field_1a8 = arg0->field_1a8;
    if (player_input_diverted != 0) {
        arg0->field_190 = lbl_80349E18;
        arg0->field_1a8 = lbl_80349E18;
    }
    if (arg0->field_19c == 0) {
        route_object_draw_blended(arg0);
    } else {
        route_object_draw_with_textures(arg0);
    }
    arg0->field_190 = field_190;
    arg0->field_1a8 = field_1a8;
    object_draw_cull_off = saved;
    player_climbing_flag = 0;
}

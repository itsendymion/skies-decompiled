typedef float f32;
typedef int s32;

typedef struct RouteInitObject {
    char pad_00[0x4];
    s32 state_04;
    s32 active_08;
    f32 value_0C;
    f32 value_10;
    s32 index_14;
    s32 count_18;
    char pad_1C[0x10];
    s32 mode_2C;
    s32 unk_30;
    s32 unk_34;
    char pad_38[0x18];
    f32 x_50;
    f32 y_54;
    f32 z_58;
    char pad_5C[0x134];
    f32 frame_190;
    char pad_194[0x14];
    f32 speed_1A8;
} RouteInitObject;

extern f32 lbl_8034BC00;
extern f32 lbl_8034BC04;
extern f32 lbl_8034BC08;
extern f32 lbl_8034BC0C;

/*
 * Initialises a route-motion record to its defaults (also inlined in
 * route_actor_task_spawn).
 */
void route_motion_record_init(RouteInitObject *obj) {
    f32 speed;
    f32 value_10;
    f32 value_0C;
    f32 zero;
    s32 one;
    s32 unk34;
    s32 unk30;
    s32 clear;
    s32 index;

    /* lbl_8034BC00 is 1.0f despite the local's name; 9000, 10000, 0.2 follow. */
    zero = lbl_8034BC00;
    index = -1;
    clear = 0;
    unk30 = 8;
    obj->z_58 = zero;
    unk34 = 6;
    one = 1;
    value_0C = lbl_8034BC04;
    obj->y_54 = zero;
    value_10 = lbl_8034BC08;
    obj->x_50 = zero;
    speed = lbl_8034BC0C;
    obj->frame_190 = zero;
    obj->index_14 = index;
    obj->count_18 = clear;
    obj->unk_30 = unk30;
    obj->unk_34 = unk34;
    obj->mode_2C = one;
    obj->state_04 = one;
    obj->value_0C = value_0C;
    obj->value_10 = value_10;
    obj->active_08 = clear;
    obj->frame_190 = zero;
    obj->speed_1A8 = speed;
}

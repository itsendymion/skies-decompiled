typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

#pragma fp_contract on

typedef struct RouteObject RouteObject;
typedef struct RouteOrigin RouteOrigin;

struct RouteOrigin {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
};

struct RouteObject {
    u8 pad_00[0x1C];
    f32 distance_1C;
    u8 pad_20[0x94];
    f32 x_B4;
    f32 y_B8;
    f32 z_BC;
    u8 pad_C0[0xC4];
    s32 state_184;
};

extern RouteOrigin *player_actor;
extern f32 math_signed_sqrt(double value);
extern const f32 lbl_80349430;
extern const f32 lbl_80349434;
extern const f32 lbl_80349438;
extern const f32 lbl_8034943C;
extern const f32 lbl_80349440;
extern const f32 lbl_80349444;

s32 path_follower_fade_by_player_distance(RouteObject *object)
{
    s32 state;
    f32 x;
    f32 y;
    f32 z;
    f32 distance;

    state = object->state_184;
    if (state == 0 && player_actor != 0) {
        x = object->x_B4 - player_actor->x_38;
        y = object->y_B8 - player_actor->y_3C;
        z = object->z_BC - player_actor->z_40;
        distance = (x * x) + (y * y) + (z * z);

        if (lbl_80349430 < distance) {
            object->distance_1C = lbl_80349434;
            state = 1;
        } else if (lbl_80349438 >= distance) {
            object->distance_1C = lbl_8034943C;
        } else {
            object->distance_1C =
                -(math_signed_sqrt(distance) - lbl_80349440) /
                lbl_80349444;
        }
    }

    return state;
}

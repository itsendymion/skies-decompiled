typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct WrappedDistanceFadeTaskState WrappedDistanceFadeTaskState;
typedef struct WrappedDistanceFadeTaskPoint WrappedDistanceFadeTaskPoint;
typedef struct WrappedDistanceFadeTaskParams WrappedDistanceFadeTaskParams;
typedef struct WrappedDistanceFadeTaskLink WrappedDistanceFadeTaskLink;

typedef struct WrappedDistanceFadeTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} WrappedDistanceFadeTaskVec3;

struct WrappedDistanceFadeTaskState {
    u8 pad_00[0x1C];
    f32 value_1C;
    u8 pad_20[0x18];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0x1C8 - 0x44];
    WrappedDistanceFadeTaskLink *link_1C8;
};

struct WrappedDistanceFadeTaskLink {
    u8 pad_00[0x10];
    WrappedDistanceFadeTaskParams *params_10;
};

struct WrappedDistanceFadeTaskParams {
    u8 pad_00[0x08];
    f32 lower_08;
    f32 upper_0C;
    s32 value_10;
};

struct WrappedDistanceFadeTaskPoint {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
};

typedef struct WrappedDistanceFadeTaskObject {
    u8 pad_00[0x19];
    u8 mode_19;
    u8 pad_1A[0x0A];
    WrappedDistanceFadeTaskState *state_24;
} WrappedDistanceFadeTaskObject;

/* Matching-only pool ownership: retain the preceding shared retail constant
 * so the compiler's eight-byte-aligned .sdata2 places zero at 0x803495E4.
 * This value belongs to the retail pool and is not used by this function. */
__declspec(section ".sdata2") const f32 lbl_803495E0 = 600.0f;

extern WrappedDistanceFadeTaskPoint *player_actor;
extern s32 player_ship_placed;
__declspec(section ".sdata2") extern const f32 lbl_8034960C;
__declspec(section ".sdata2") extern const f32 lbl_80349610;
__declspec(section ".sdata2") extern const f32 lbl_80349614;
__declspec(section ".sdata2") extern const f32 lbl_80349618;
__declspec(section ".sdata2") extern const f32 lbl_8034961C;
extern void route_following_task(WrappedDistanceFadeTaskObject *object);

static inline f32 absolute_float(f32 value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

static inline f32 wrapped_max_distance(WrappedDistanceFadeTaskState *state, WrappedDistanceFadeTaskPoint *reference) {
    WrappedDistanceFadeTaskVec3 point;
    f32 distance_max;
    point.x = absolute_float(reference->x_38 - state->x_38);
    point.z = absolute_float(reference->z_40 - state->z_40);
    point.x = point.x < (lbl_8034960C - point.x)
                  ? point.x : (lbl_8034960C - point.x);
    point.z = point.z < (lbl_80349610 - point.z)
                  ? point.z : (lbl_80349610 - point.z);
    point.y = absolute_float(reference->y_3C - state->y_3C);
    distance_max = point.x > (point.y > point.z ? point.y : point.z)
                       ? point.x
                       : (point.y > point.z ? point.y : point.z);

    return distance_max;
}

#pragma fp_contract on
void wrapped_distance_fade_task(WrappedDistanceFadeTaskObject *object) {
    WrappedDistanceFadeTaskState *state = object->state_24;
    WrappedDistanceFadeTaskParams *params = state->link_1C8->params_10;
    f32 distance_max;
    f32 result;

    if (player_actor == 0) {
        return;
    }
    if (object->mode_19 != 0xFF && player_ship_placed == 0) {
        return;
    }

    distance_max = wrapped_max_distance(state, player_actor);

    result = distance_max < params->lower_08
                 ? lbl_80349614
                 : distance_max >= params->upper_0C
                       ? lbl_80349618
                       : (distance_max - params->upper_0C) /
                             (params->upper_0C - params->lower_08);
    state->value_1C = result;
    state->link_1C8->params_10->value_10 =
        (s32)(distance_max * lbl_8034961C) + 0x100;
    route_following_task(object);
}

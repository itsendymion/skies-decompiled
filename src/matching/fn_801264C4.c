typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Sample {
    Vec3 position;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
    u8 pad_18[0x0C];
} Sample;

typedef struct Spring {
    s32 enabled;
    f32 current;
    f32 velocity;
    f32 unused;
    f32 target;
    f32 scale;
    f32 damping;
} Spring;

typedef struct Controller {
    s32 initialized;
    f32 sample;
    f32 scale;
    f32 damping;
    f32 response;
    Spring z_spring;
    Spring x_spring;
    Spring y_spring;
    Sample moving_sample;
    Sample previous_sample;
    Sample positive_sample;
    Sample center_sample;
    Sample negative_sample;
} Controller;

typedef struct State {
    u8 pad_00[0x38];
    u8 transform_38[0x0C];
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} State;

extern const f32 lbl_8034A19C;
extern const f32 lbl_8034A1A4;
extern const f32 lbl_8034A1C8;
extern const f32 lbl_8034A1E4;
extern const f32 lbl_8034A1F8;
extern const f64 lbl_8034A200;
extern const f64 lbl_8034A208;
extern const f32 lbl_8034A210;
extern const f32 lbl_8034A214;
extern const f64 lbl_8034A218;
extern const f64 lbl_8034A220;
extern const f64 lbl_8034A228;
extern const f32 lbl_8034A230;

extern void *memset(void *destination, int value, unsigned long size);
extern void ship_lane_sample_with_facing(void *transform, s32 index, f32 value);
extern void ship_lane_table_sample(Sample *sample, s32 index, f32 value);
extern f32 vector_length(const Vec3 *vector);
extern f32 angle_sine_16bit(s32 angle);
extern f64 fn_802629B0(f32 y, f64 x);

static inline s32 normalize_angle(s32 angle)
{
    angle &= 0xFFFF;
    if (angle >= 0x8000) {
        angle = -(0x10000 - angle);
    }
    return angle;
}

static inline void normalize_angle_in_place(s32 *angle)
{
    *angle &= 0xFFFF;
    if (*angle >= 0x8000) {
        *angle = -(0x10000 - *angle);
    }
}

static inline s32 update_spring(Spring *spring)
{
    f32 result;

    if (spring->enabled == 0) {
        result = spring->current;
    } else {
        s32 difference = (s32)(spring->target - spring->current);

        spring->velocity +=
            (f32)(lbl_8034A218 * angle_sine_16bit(difference));
        spring->velocity *= spring->damping;
        spring->current += (f32)(lbl_8034A220 *
            (spring->velocity /
             (lbl_8034A228 * (lbl_8034A1E4 * spring->scale))));
        result = spring->current;
    }

    return normalize_angle((s32)result);
}


static inline void spring_set(Spring *spring, f32 current, f32 target, f32 scale, f32 damping)
{
    spring->current = current;
    spring->velocity = lbl_8034A19C;
    spring->unused = lbl_8034A19C;
    spring->target = target;
    spring->scale = scale;
    spring->damping = damping;
    spring->enabled = 1;
}

void ship_selector_spring_bank_yaw_pitch(State *state, Controller *controller)
{
    Vec3 difference;
    f32 length;
    f32 arc_angle;
    f32 blend;
    f32 center_value;
    f32 moving_value;
    f32 angle_delta;
    f32 scaled_angle;
    f32 response_scale;
    s32 angle;
    s32 target_angle;
    s32 center_angle;
    s32 moving_angle;
    s32 raw_center_angle;
    s32 raw_moving_angle;

    if (controller->initialized == 0) {
        controller->initialized = 1;
        ship_lane_sample_with_facing(state->transform_38, 1, lbl_8034A19C);

        memset(&controller->z_spring, 0, sizeof(controller->z_spring));
        spring_set(&controller->z_spring, state->angle_z, state->angle_z, controller->scale, controller->damping);
        memset(&controller->y_spring, 0, sizeof(controller->y_spring));
        spring_set(&controller->y_spring, state->angle_y, state->angle_y, controller->scale, controller->damping);
        memset(&controller->x_spring, 0, sizeof(controller->x_spring));
        spring_set(&controller->x_spring, state->angle_x, state->angle_x, controller->scale, controller->damping);
    }

    ship_lane_table_sample(&controller->center_sample, 1, lbl_8034A19C);
    ship_lane_table_sample(&controller->positive_sample, 1, lbl_8034A1A4);
    ship_lane_table_sample(&controller->negative_sample, 1, lbl_8034A1C8);
    ship_lane_table_sample(&controller->moving_sample, 1, controller->sample);
    ship_lane_table_sample(&controller->previous_sample, 1,
                 (f32)(controller->sample - lbl_8034A200));

    normalize_angle_in_place(&state->angle_x);
    normalize_angle_in_place(&state->angle_y);
    normalize_angle_in_place(&state->angle_z);

    difference.x = controller->center_sample.position.x -
                   controller->negative_sample.position.x;
    difference.y = controller->center_sample.position.y -
                   controller->negative_sample.position.y;
    difference.z = controller->center_sample.position.z -
                   controller->negative_sample.position.z;
    length = vector_length(&difference);

    normalize_angle_in_place(&state->angle_x);
    normalize_angle_in_place(&state->angle_y);
    normalize_angle_in_place(&state->angle_z);

    angle = normalize_angle(state->angle_y);
    normalize_angle_in_place(&controller->negative_sample.angle_y);
    angle = normalize_angle(angle - controller->negative_sample.angle_y);
    arc_angle =
        (f32)fn_802629B0(lbl_8034A1F8 *
                         (length * angle_sine_16bit(angle * 30)),
                         lbl_8034A208);
    scaled_angle = lbl_8034A214 * arc_angle;
    response_scale = controller->response / lbl_8034A210;
    target_angle = (s32)scaled_angle;
    controller->z_spring.target =
        response_scale * target_angle;

    state->angle_z -= update_spring(&controller->z_spring);

    controller->y_spring.target =
        (f32)normalize_angle(controller->moving_sample.angle_y);
    state->angle_y = update_spring(&controller->y_spring);

    raw_moving_angle = controller->moving_sample.angle_x;
    raw_center_angle = controller->center_sample.angle_x;
    moving_angle = raw_moving_angle & 0xFFFF;
    if (moving_angle >= 0x8000) {
        moving_angle = -(0x10000 - moving_angle);
    }
    center_angle = raw_center_angle & 0xFFFF;
    if (center_angle >= 0x8000) {
        center_angle = -(0x10000 - center_angle);
    }
    moving_value = (f32)moving_angle;
    center_value = (f32)center_angle;
    angle_delta = moving_value - center_value;
    blend = lbl_8034A230;
    controller->x_spring.target =
        angle_delta * blend + (f32)center_angle;
    state->angle_x = update_spring(&controller->x_spring);
}

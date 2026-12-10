typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800D6974Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800D6974Vec3;

typedef struct Fn800D6974Matrix {
    f32 values[4][4];
} Fn800D6974Matrix;

typedef struct Fn800D6974Record {
    s32 count_00;
    u8 pad_04[0x24];
    s32 phase_28;
    s32 phase_2C;
    s32 speed_30;
    s32 speed_34;
} Fn800D6974Record;

typedef struct Fn800D6974Route {
    s32 count_00;
    u8 pad_04[8];
    void *animation_0C;
    void *extra_10;
} Fn800D6974Route;

typedef struct Fn800D6974Animation {
    u8 pad_00[4];
    u32 length_04;
} Fn800D6974Animation;

typedef struct Fn800D6974Context {
    u8 pad_00[0x10];
    Fn800D6974Record *record_10;
    u8 pad_14[8];
    Fn800D6974Route *route_1C;
} Fn800D6974Context;

typedef struct Fn800D6974Attached {
    u8 pad_00[0x0C];
    void *animation_0C;
    f32 frame_10;
} Fn800D6974Attached;

typedef struct Fn800D6974State {
    u8 pad_000[0x38];
    Fn800D6974Vec3 position_038;
    s32 rotation_044[3];
    u8 pad_050[0x0C];
    Fn800D6974Vec3 direction_05C;
    u8 pad_068[0x4C];
    Fn800D6974Vec3 offset_0B4;
    u8 pad_0C0[0x98];
    Fn800D6974Vec3 reference_158;
    u8 pad_164[0x50];
    Fn800D6974Attached *attached_1B4;
    u8 pad_1B8[0x10];
    Fn800D6974Context *context_1C8;
    u8 pad_1CC[0x22];
    s8 branch_1EE;
    u8 pad_1EF[0x5D];
    f32 speed_24C;
} Fn800D6974State;

extern const f32 lbl_80349500;
extern const f32 lbl_80349504;
extern const f32 lbl_80349510;
extern const f32 lbl_80349514;
extern const Fn800D6974Vec3 lbl_802B15A0;

extern void path_object_apply_frame(Fn800D6974Attached *attached);
extern void actor_switch_motion(s32 target, Fn800D6974State *state, f32 phase);
extern void motion_first_node_difference(Fn800D6974Vec3 *out, f32 first_frame, void *animation, f32 second_frame);
extern void render_matrix_set_identity(Fn800D6974Matrix *matrix);
extern void render_matrix_rotate_zyx(Fn800D6974Matrix *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(Fn800D6974Matrix *matrix, Fn800D6974Vec3 *source, Fn800D6974Vec3 *destination);
extern void render_matrix_translate(Fn800D6974Matrix *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(Fn800D6974Matrix *matrix, Fn800D6974Vec3 *source, Fn800D6974Vec3 *destination);

static inline void *fn_800D6974_valid(void *pointer)
{
    void *result = 0;

    if (pointer != 0) {
        result = pointer;
    }
    return result;
}

void door_actor_motion_start(Fn800D6974State *state)
{
    Fn800D6974Matrix rotation;
    Fn800D6974Matrix world;
    Fn800D6974Vec3 position;
    Fn800D6974Vec3 origin;
    Fn800D6974Context *context;
    Fn800D6974Animation *animation;
    Fn800D6974Attached *attached;
    Fn800D6974Record *record;
    Fn800D6974Route *route;
    f32 speed;
    s32 value;

    context = state->context_1C8;
    attached = state->attached_1B4;
    route = context->route_1C;
    animation = route->count_00 > 3 ? fn_800D6974_valid(route->extra_10) : 0;
    record = context->record_10;
    if (animation != 0) {
        if (record->count_00 > 12) {
            value = record->speed_34;
        } else {
            value = 100;
        }
        speed = lbl_80349510 * (f32)value;
    } else {
        if (record->count_00 > 12) {
            value = record->speed_34;
        } else {
            value = -100;
        }
        speed = lbl_80349510 * (f32)value;
        animation = route->count_00 > 2 ? fn_800D6974_valid(route->animation_0C) : 0;
    }
    attached->animation_0C = animation;
    state->speed_24C = speed;
    if (lbl_80349504 > speed) {
        attached->frame_10 = (f32)animation->length_04 - lbl_80349500;
    } else {
        attached->frame_10 = lbl_80349504;
    }
    path_object_apply_frame(attached);
    if (record->count_00 > 10) {
        value = record->phase_2C;
    } else {
        value = 0;
    }
    actor_switch_motion(1, state, lbl_80349510 * (f32)value);
    state->branch_1EE = 1;
    motion_first_node_difference(&position, lbl_80349514 * speed + attached->frame_10, animation, attached->frame_10);
    render_matrix_set_identity(&rotation);
    render_matrix_rotate_zyx(&rotation, state->rotation_044[0], state->rotation_044[1], state->rotation_044[2]);
    render_matrix_transform_direction(&rotation, &position, &state->direction_05C);
    origin = lbl_802B15A0;
    render_matrix_set_identity(&world);
    render_matrix_translate(&world, state->position_038.x, state->position_038.y, state->position_038.z);
    render_matrix_rotate_zyx(&world, state->rotation_044[0], state->rotation_044[1], state->rotation_044[2]);
    render_matrix_translate(&world, state->offset_0B4.x, state->offset_0B4.y, state->offset_0B4.z);
    render_matrix_transform_point(&world, &origin, &state->reference_158);
}

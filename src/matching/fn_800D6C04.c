typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800D6C04Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800D6C04Vec3;

typedef struct Fn800D6C04Matrix {
    f32 values[4][4];
} Fn800D6C04Matrix;

typedef struct Fn800D6C04Record {
    s32 count_00;
    u8 pad_04[0x24];
    s32 phase_28;
    u8 pad_2C[4];
    s32 speed_30;
} Fn800D6C04Record;

typedef struct Fn800D6C04Route {
    s32 count_00;
    u8 pad_04[8];
    void *animation_0C;
} Fn800D6C04Route;

typedef struct Fn800D6C04Animation {
    u8 pad_00[4];
    u32 length_04;
} Fn800D6C04Animation;

typedef struct Fn800D6C04Context {
    u8 pad_00[0x10];
    Fn800D6C04Record *record_10;
    u8 pad_14[8];
    Fn800D6C04Route *route_1C;
} Fn800D6C04Context;

typedef struct Fn800D6C04Attached {
    u8 pad_00[0x0C];
    void *animation_0C;
    f32 frame_10;
} Fn800D6C04Attached;

typedef struct Fn800D6C04State {
    u8 pad_000[0x38];
    Fn800D6C04Vec3 position_038;
    s32 rotation_044[3];
    u8 pad_050[0x0C];
    Fn800D6C04Vec3 direction_05C;
    u8 pad_068[0x4C];
    Fn800D6C04Vec3 offset_0B4;
    u8 pad_0C0[0x98];
    Fn800D6C04Vec3 reference_158;
    u8 pad_164[0x50];
    Fn800D6C04Attached *attached_1B4;
    u8 pad_1B8[0x10];
    Fn800D6C04Context *context_1C8;
    u8 pad_1CC[0x22];
    s8 branch_1EE;
    u8 pad_1EF[0x5D];
    f32 speed_24C;
} Fn800D6C04State;

extern const f32 lbl_80349500;
extern const f32 lbl_80349504;
extern const f32 lbl_80349510;
extern const f32 lbl_80349514;
extern const Fn800D6C04Vec3 lbl_802B15A0;

extern void path_object_apply_frame(Fn800D6C04Attached *attached);
extern void actor_switch_motion(s32 target, Fn800D6C04State *state, f32 phase);
extern void motion_first_node_difference(Fn800D6C04Vec3 *out, f32 first_frame, void *animation, f32 second_frame);
extern void render_matrix_set_identity(Fn800D6C04Matrix *matrix);
extern void render_matrix_rotate_zyx(Fn800D6C04Matrix *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_direction(Fn800D6C04Matrix *matrix, Fn800D6C04Vec3 *source, Fn800D6C04Vec3 *destination);
extern void render_matrix_translate(Fn800D6C04Matrix *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(Fn800D6C04Matrix *matrix, Fn800D6C04Vec3 *source, Fn800D6C04Vec3 *destination);

void door_motion_start(Fn800D6C04State *state)
{
    Fn800D6C04Matrix rotation;
    Fn800D6C04Matrix world;
    Fn800D6C04Vec3 position;
    Fn800D6C04Vec3 origin;
    Fn800D6C04Context *context;
    Fn800D6C04Animation *animation;
    Fn800D6C04Record *record;
    Fn800D6C04Attached *attached;
    Fn800D6C04Route *route;
    f32 speed;
    s32 value;

    context = state->context_1C8;
    attached = state->attached_1B4;
    record = context->record_10;

    if (record->count_00 > 11) {
        value = record->speed_30;
    } else {
        value = 100;
    }
    speed = lbl_80349510 * (f32)value;
    route = context->route_1C;
    if (route->count_00 > 2) {
        animation = 0;
        if (route->animation_0C != 0) {
            animation = route->animation_0C;
        }
    } else {
        animation = 0;
    }
    attached->animation_0C = animation;
    state->speed_24C = speed;
    if (lbl_80349504 > speed) {
        attached->frame_10 = (f32)animation->length_04 - lbl_80349500;
    } else {
        attached->frame_10 = lbl_80349504;
    }
    path_object_apply_frame(attached);
    if (record->count_00 > 9) {
        value = record->phase_28;
    } else {
        value = 0;
    }
    actor_switch_motion(0, state, lbl_80349510 * (f32)value);
    state->branch_1EE = 0;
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

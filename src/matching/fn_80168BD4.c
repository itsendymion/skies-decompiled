typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

typedef struct SfxListenerVolumePanTask SfxListenerVolumePanTask;
typedef struct SfxListenerVolumePanPayload SfxListenerVolumePanPayload;

struct SfxListenerVolumePanTask {
    void *callback_00;
    SfxListenerVolumePanTask *next_04;
    SfxListenerVolumePanTask *parent_08;
    void *context_0C;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1A;
    u8 child_count_1B;
    u32 value_1C;
    f32 value_20;
    SfxListenerVolumePanPayload *payload_24;
};

struct SfxListenerVolumePanPayload {
    u32 field_00;
    u32 field_04;
    s32 field_08;
    u8 value_0C;
    u8 value_0D;
    s8 index_0E;
    s8 result_0F;
    s16 value_10;
    u16 value_12;
    u32 field_14;
    u32 packed_18;
    f32 first_1C;
    f32 second_20;
    f32 third_24;
    f32 fourth_28;
    SfxListenerVolumePanTask *task_2C;
    SfxListenerVolumePanTask *previous_30;
    SfxListenerVolumePanTask *next_34;
};

extern const f32 lbl_8034AB08;
extern const f32 lbl_8034AB24;
extern const f32 lbl_8034AB40;
extern const f32 lbl_8034AB44;
extern const f32 lbl_8034AB48;
extern const f64 lbl_8034AB50;
extern u64 sound_emitter_pans;
extern f32 camera_view[];

extern void *actor_find_by_id(u32 id);
extern void *actor_script_target(void *object);
extern s32 stage_is_open_sky(void);
extern void actor_node_pose_sample_at(void *object, s32 mode, f32 *first, s32 first_mode,
                        f32 *second, s32 second_mode, s32 final_mode);
extern f64 fn_802629F0(f64 base, f64 exponent);
extern f64 fn_802629B0(f32 y, f32 x);
extern f32 angle_sine_16bit(s32 angle);
extern f32 math_signed_sqrt(f64 value);

s32 sfx_listener_volume_pan(SfxListenerVolumePanPayload *state)
{
    SfxListenerVolumePanTask *task;
    void *object;
    void *view;
    f32 output[3];
    f32 input[3];
    f32 horizontal;
    f32 vertical;
    f32 distance;
    f32 total;
    f32 first_angle;
    f32 second_angle;
    s32 stored_angle;
    s32 result;
    s32 angle_a;
    s32 angle_b;

    task = state->task_2C;
    if (task != 0) {
        object = task->payload_24;
    } else {
        object = actor_find_by_id(state->packed_18 >> 16);
    }

    if (object == 0 && stage_is_open_sky() != 0) {
        return -0x7F;
    }

    view = actor_script_target(object);
    input[0] = state->first_1C;
    input[1] = state->second_20;
    input[2] = state->third_24;
    actor_node_pose_sample_at(view, 3, output, 0, input, 0, 1);

    horizontal = (f32)fn_802629F0(camera_view[1] - output[1], lbl_8034AB50);
    vertical = (f32)fn_802629F0(camera_view[0] - output[0], lbl_8034AB50);
    distance = (f32)fn_802629F0(camera_view[2] - output[2], lbl_8034AB50);
    total = vertical + horizontal;
    total = distance + total;

    if (state->index_0E >= 0) {
        first_angle = (f32)fn_802629B0(output[0] - camera_view[0],
                                       output[2] - camera_view[2]);
        second_angle = (f32)fn_802629B0(camera_view[3], camera_view[5]);
        angle_a = (s32)(lbl_8034AB48 * first_angle);
        angle_b = (s32)(lbl_8034AB48 * second_angle);
        result = angle_b - angle_a;
        stored_angle = (s32)(lbl_8034AB40 *
                             (lbl_8034AB44 *
                              (lbl_8034AB24 - angle_sine_16bit(result))));
        if (state->index_0E < 2) {
            ((u8 *)&sound_emitter_pans)[state->index_0E] = (u8)stored_angle;
        }
    }

    result = (s8)(state->packed_18 & 0xFF);
    if (total >= lbl_8034AB08 && state->fourth_28 >= lbl_8034AB08) {
        if (total > (f32)fn_802629F0(state->fourth_28, lbl_8034AB50)) {
            result = -0x7F;
        } else {
            f32 radius = state->fourth_28;
            result = (s32)(s8)(lbl_8034AB24 +
                               (f32)(result + 0x7E) *
                                   ((radius - math_signed_sqrt(total)) / radius) -
                               lbl_8034AB40);
        }
    }

    return result;
}

typedef float f32;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SourceData {
    char pad_00[0x1C];
    Vec3f vector;
} SourceData;

typedef struct OutputData {
    char pad_00[0x10];
    f32 value_10;
    char pad_14[0x3C];
    s32 flags_50;
} OutputData;

typedef struct Motion {
    s16 mode_00;
    s16 limit_02;
    Vec3f position_04;
    Vec3f target_10;
    s16 steps_1C;
    s16 count_1E;
    s16 wait_20;
} Motion;

typedef struct TaskPayload {
    SourceData *source;
    OutputData *output;
    Motion motion_08;
    Vec3f step_2C;
    Vec3f origin_38;
    f32 speed_44;
    s16 mode_48;
    s16 axis_4A;
    s16 counter;
    s16 field_4E;
} TaskPayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    TaskPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags_18;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

extern const f32 lbl_80348138;
extern const f32 lbl_8034813C;
extern const f32 lbl_80348140;

extern void battle_stage_path_start_next_segment(TaskObject *task);
extern void vector_normalise(Vec3f *vector);

static inline void scale_vector(Vec3f *vector, Vec3f *source, Motion *motion)
{
    vector->x = source->x * (f32)motion->steps_1C;
    vector->y = source->y * (f32)motion->steps_1C;
    vector->z = source->z * (f32)motion->steps_1C;
}

static inline s32 reached_target(TaskPayload *payload, Motion *motion, SourceData *source)
{
    s32 axis = payload->axis_4A;
    f32 position = (&motion->position_04.x)[axis];
    f32 current = (&source->vector.x)[axis];
    if (position > (&motion->target_10.x)[axis]) {
        if (current >= position) {
            return 1;
        }
    } else if (current <= position) {
        return 1;
    }
    return 0;
}

static inline void finish_segment(TaskObject *task, TaskPayload *payload, Motion *motion)
{
    if (motion->wait_20 != 0) {
        payload->field_4E = 0;
        task->state = 1;
    } else {
        battle_stage_path_start_next_segment(task);
    }
}

#pragma fp_contract on
void battle_stage_path_handler(TaskObject *task)
{
    SourceData *source;
    TaskPayload *payload;
    Motion *motion;
    OutputData *output;
    Vec3f delta;
    s32 i;

    payload = task->inner->payload;
    output = payload->output;
    motion = &payload->motion_08;
    source = payload->source;
    output->flags_50 |= 0x80000000;

    switch (task->state) {
    case 0:
        if (motion->steps_1C == 0) {
            task->state = 3;
        }
        delta.x = motion->position_04.x - motion->target_10.x;
        delta.y = motion->position_04.y - motion->target_10.y;
        delta.z = motion->position_04.z - motion->target_10.z;
        vector_normalise(&delta);
        scale_vector(&payload->step_2C, &delta, motion);
        for (i = 0; i < 3; i++) {
            (&payload->origin_38.x)[i] = (&motion->position_04.x)[i] - (&payload->step_2C.x)[i] * (f32)motion->count_1E;
            if ((&motion->position_04.x)[i] != (&motion->target_10.x)[i]) {
                payload->axis_4A = i;
            }
        }
        if (motion->mode_00 == 0 && motion->count_1E != 0) {
            payload->speed_44 = lbl_8034813C / (f32)motion->count_1E;
        }
        if (lbl_80348140 != payload->speed_44) {
            output->value_10 = lbl_80348138;
            payload->mode_48 = 0;
        } else {
            payload->mode_48 = 1;
        }
        task->state = 2;
        break;

    case 2:
        switch (payload->mode_48) {
        case 0:
            output->value_10 += payload->speed_44;
            if (output->value_10 >= 0.0f) {
                output->value_10 = 0.0f;
                payload->mode_48 = 1;
            }
            break;
        case 1:
            output->flags_50 &= 0x7FFFFFFF;
            if (lbl_80348140 != payload->speed_44) {
                if (reached_target(payload, motion, source) == 1) {
                    payload->mode_48 = 2;
                }
            } else {
                if (reached_target(payload, motion, source) == 1) {
                    finish_segment(task, payload, motion);
                }
            }
            break;
        case 2:
            output->value_10 -= payload->speed_44;
            if (output->value_10 <= -1.0f) {
                output->value_10 = -1.0f;
                finish_segment(task, payload, motion);
            }
            break;
        }
        source->vector.x += payload->step_2C.x;
        source->vector.y += payload->step_2C.y;
        source->vector.z += payload->step_2C.z;
        break;

    case 1:
        payload->field_4E++;
        if (payload->field_4E >= motion->wait_20) {
            battle_stage_path_start_next_segment(task);
        }
        break;

    case 3:
        output->value_10 = lbl_80348138;
        break;

    case 4:
        task->flags_18 |= 0x40;
        break;
    }
}
#pragma fp_contract reset

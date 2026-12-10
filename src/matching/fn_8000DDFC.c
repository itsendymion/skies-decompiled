typedef float f32;
typedef signed int s32;
typedef unsigned char u8;

typedef struct OutputState {
    void *owner;
    char pad_04[0x1C];
    f32 value_20;
} OutputState;

typedef struct AnglePayload {
    f32 scale;
    f32 step;
    f32 angle;
    OutputState *output;
} AnglePayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    AnglePayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

extern const f32 lbl_80348154;
extern f32 angle_sine_16bit(s32 angle);

void battle_stage_sine_bob_task(TaskObject *task)
{
    AnglePayload *payload = task->inner->payload;
    OutputState *output = payload->output;
    f32 angle;
    f32 step;

    if (output->owner == 0) {
        task->state = 3;
    }

    switch (task->state) {
    case 0:
        angle = payload->angle;
        step = payload->step;
        payload->angle = angle + step;
        if (payload->angle >= 360.0f) {
            payload->angle -= 360.0f;
        }
        output->value_20 =
            payload->scale * angle_sine_16bit((s32)(lbl_80348154 * payload->angle));
        break;
    case 3:
        task->flags |= 0x40;
        break;
    }
}

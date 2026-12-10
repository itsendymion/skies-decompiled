typedef float f32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct OutputState {
    void *owner;
    char pad_04[0x1C];
    f32 value_20;
} OutputState;

typedef struct StepPayload {
    f32 step;
    s16 mode;
    char pad_06[2];
    OutputState *output;
} StepPayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    StepPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

extern const f32 lbl_80348140;

void battle_stage_step_task(TaskObject *task) {
    StepPayload *payload = task->inner->payload;
    OutputState *output = payload->output;

    if (output->owner == 0) {
        task->state = 3;
    }

    switch (task->state) {
    case 0:
        if (payload->mode != 1) {
            return;
        }
        if (output->value_20 <= lbl_80348140) {
            output->value_20 += payload->step;
        } else {
            output->value_20 -= payload->step;
        }
        return;
    case 3:
        task->flags |= 0x40;
        return;
    }
}

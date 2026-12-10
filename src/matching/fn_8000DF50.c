typedef int s32;
typedef unsigned char u8;

typedef struct PositionState {
    void *owner;
    char pad_04[0x24];
    s32 x_28;
    s32 y_2C;
    s32 z_30;
} PositionState;

typedef struct PositionPayload {
    s32 x_step;
    s32 y_step;
    s32 z_step;
    s32 reverse;
    char pad_10[0xC];
    PositionState *position;
} PositionPayload;

typedef struct TaskInner {
    char pad_00[0x4C];
    PositionPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

void battle_stage_rotation_task(TaskObject *task) {
    PositionState *position;
    PositionPayload *payload;

    payload = task->inner->payload;
    position = payload->position;

    if (position->owner == 0) {
        task->state = 3;
    }

    switch (task->state) {
    case 0:
        if (payload->reverse == 0) {
            position->x_28 += payload->x_step;
        } else {
            position->x_28 -= payload->x_step;
        }
        if (payload->reverse == 0) {
            position->y_2C += payload->y_step;
        } else {
            position->y_2C -= payload->y_step;
        }
        if (payload->reverse == 0) {
            position->z_30 += payload->z_step;
        } else {
            position->z_30 -= payload->z_step;
        }
        return;
    case 3:
        task->flags |= 0x40;
        return;
    }
}

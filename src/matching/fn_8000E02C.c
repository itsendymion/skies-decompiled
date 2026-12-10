typedef unsigned short u16;
typedef unsigned char u8;

typedef struct DelayPayload {
    u16 counter;
    u16 limit;
    char dispatch_data[1];
} DelayPayload;

typedef struct TaskInner {
    void *owner;
    char pad_04[0x48];
    DelayPayload *payload;
} TaskInner;

typedef struct TaskObject {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    TaskInner *inner;
} TaskObject;

extern void *chunk_edit_first_drawable_forward(void *target, void *payload, int mode);

void battle_stage_delayed_motion_task(TaskObject *task) {
    TaskInner *inner = task->inner;
    DelayPayload *payload = inner->payload;

    if (inner->owner == 0) {
        task->state = 3;
    }
    switch (task->state) {
    case 0:
        if (payload->counter >= payload->limit) {
            task->state = 1;
        } else {
            payload->counter++;
        }
        break;
    case 1:
        chunk_edit_first_drawable_forward(inner->owner, payload->dispatch_data, 0);
        break;
    case 3:
        task->flags |= 0x40;
        break;
    }
}

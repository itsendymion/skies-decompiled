typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn800C86ECTask Fn800C86ECTask;
typedef void (*Fn800C86ECCallback)(Fn800C86ECTask* task);

struct Fn800C86ECTask {
    Fn800C86ECCallback callback_00;
    u8 pad_04[0x14];
    u8 flags_18;
    u8 pad_19[0x07];
    f32 value_20;
    u8 pad_24[0x29C];
};

typedef struct Fn800C86ECCount {
    u32 count_00;
} Fn800C86ECCount;

typedef struct Fn800C86ECState {
    u8 pad_00[0x10];
    Fn800C86ECCount* count_10;
    u8 pad_14[0x04];
    Fn800C86ECTask* tasks_18;
} Fn800C86ECState;

extern const f32 lbl_80349154;
extern void task_queue_by_priority(Fn800C86ECTask* task);

s32 map_cell_run_objects(Fn800C86ECState* state, s32 expire_negative) {
    Fn800C86ECTask* task;
    u32 index;
    s32 active;

    active = 0;
    index = 0;
    task = state->tasks_18;
    while (index < state->count_10->count_00) {
        if (task->callback_00 != 0 && (task->flags_18 & 0x40) == 0) {
            if (expire_negative != 0 && task->value_20 < lbl_80349154) {
                task_queue_by_priority(task);
            } else {
                task->callback_00(task);
            }

            if ((task->flags_18 & 0x40) == 0) {
                active = 1;
            }
        }

        task++;
        index++;
    }

    return active;
}

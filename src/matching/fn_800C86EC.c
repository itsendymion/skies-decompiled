typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct MapCellRunObjectsTask MapCellRunObjectsTask;
typedef void (*Fn800C86ECCallback)(MapCellRunObjectsTask* task);

struct MapCellRunObjectsTask {
    Fn800C86ECCallback callback_00;
    u8 pad_04[0x14];
    u8 flags_18;
    u8 pad_19[0x07];
    f32 value_20;
    u8 pad_24[0x29C];
};

typedef struct MapCellRunObjectsCount {
    u32 count_00;
} MapCellRunObjectsCount;

typedef struct MapCellRunObjectsState {
    u8 pad_00[0x10];
    MapCellRunObjectsCount* count_10;
    u8 pad_14[0x04];
    MapCellRunObjectsTask* tasks_18;
} MapCellRunObjectsState;

extern const f32 lbl_80349154;
extern void task_queue_by_priority(MapCellRunObjectsTask* task);

s32 map_cell_run_objects(MapCellRunObjectsState* state, s32 expire_negative) {
    MapCellRunObjectsTask* task;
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

typedef signed int s32;
typedef unsigned char u8;

typedef struct ModelLoadCancelBackgroundState {
    u8 data_00[0x10];
    s32 cancel_10;
} ModelLoadCancelBackgroundState;

typedef struct ModelLoadCancelBackgroundTask {
    u8 data_00[0x24];
    ModelLoadCancelBackgroundState *state_24;
} ModelLoadCancelBackgroundTask;

extern ModelLoadCancelBackgroundTask *model_load_tasks[16];

void model_load_cancel_background(ModelLoadCancelBackgroundTask *task)
{
    s32 index;

    for (index = 0; index < 16; index++) {
        if (model_load_tasks[index] == task) {
            break;
        }
    }

    if (index < 16) {
        task->state_24->cancel_10 = 1;
    }
}

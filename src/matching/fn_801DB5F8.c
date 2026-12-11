typedef signed int s32;
typedef unsigned char u8;

typedef struct ModelLoadBackgroundStatusState {
    u8 data_00[0x14];
    s32 status_14;
} ModelLoadBackgroundStatusState;

typedef struct ModelLoadBackgroundStatusTask {
    u8 data_00[0x24];
    ModelLoadBackgroundStatusState *state_24;
} ModelLoadBackgroundStatusTask;

extern ModelLoadBackgroundStatusTask *model_load_tasks[16];

s32 model_load_background_status(ModelLoadBackgroundStatusTask *task)
{
    s32 index;

    for (index = 0; index < 16; index++) {
        if (model_load_tasks[index] == task) {
            break;
        }
    }

    if (index >= 16) {
        return 0;
    }

    return task->state_24->status_14;
}

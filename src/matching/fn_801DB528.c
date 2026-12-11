typedef signed int s32;
typedef unsigned char u8;

typedef struct ModelLoadTakeBackgroundState {
    u8 data_00[0x8];
    void *result_08;
    u8 data_0C[0x8];
    s32 status_14;
} ModelLoadTakeBackgroundState;

typedef struct ModelLoadTakeBackgroundTask {
    u8 data_00[0x24];
    ModelLoadTakeBackgroundState *state_24;
} ModelLoadTakeBackgroundTask;

extern ModelLoadTakeBackgroundTask *model_load_tasks[16];

void *model_load_take_background(ModelLoadTakeBackgroundTask *task)
{
    s32 index;
    void *result;
    ModelLoadTakeBackgroundState *state;

    for (index = 0; index < 16; index++) {
        if (model_load_tasks[index] == task) {
            break;
        }
    }

    if (index >= 16) {
        return 0;
    }

    state = task->state_24;
    result = 0;
    if (state->status_14 == 1) {
        result = state->result_08;
        state->result_08 = 0;
    }
    return result;
}

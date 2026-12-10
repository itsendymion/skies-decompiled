typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801DB5F8State {
    u8 data_00[0x14];
    s32 status_14;
} Fn801DB5F8State;

typedef struct Fn801DB5F8Task {
    u8 data_00[0x24];
    Fn801DB5F8State *state_24;
} Fn801DB5F8Task;

extern Fn801DB5F8Task *model_load_tasks[16];

s32 model_load_background_status(Fn801DB5F8Task *task)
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

typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801DB764State {
    u8 data_00[0x10];
    s32 cancel_10;
} Fn801DB764State;

typedef struct Fn801DB764Task {
    u8 data_00[0x24];
    Fn801DB764State *state_24;
} Fn801DB764Task;

extern Fn801DB764Task *model_load_tasks[16];

void model_load_cancel_background(Fn801DB764Task *task)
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

typedef unsigned char u8;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 pad_00[4];
    s32 value;
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1a[0x0a];
    BootstrapResult* result;
} BootstrapTask;

extern BootstrapTask* startup_task;

s32 startup_sequence_result(void) {
    if (startup_task->state == 7) {
        return startup_task->result->value;
    }
    return -1;
}

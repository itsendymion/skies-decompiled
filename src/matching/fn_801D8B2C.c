typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 state;
    u8 pad_01[0x0b];
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x24];
    BootstrapResult* result;
} BootstrapTask;

extern void* task_layer4;
extern BootstrapTask* startup_task;
extern BootstrapResult* startup_state;

extern void startup_sequence_step(void);
extern BootstrapTask* task_set_task(void* owner, void (*callback)(void));
extern BootstrapResult* arena_allocate_tracked(s32 size);
extern void* memset(void* dest, s32 value, u32 size);

void startup_task_make(void) {
    BootstrapResult* result;

    startup_task = task_set_task(task_layer4, startup_sequence_step);
    startup_task->result = arena_allocate_tracked(sizeof(BootstrapResult));
    startup_task->result->state = 0;
    result = startup_task->result;
    startup_state = result;
    memset(result, 0, sizeof(BootstrapResult));
}

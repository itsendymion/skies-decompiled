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
extern BootstrapTask* lbl_80347654;
extern BootstrapResult* lbl_80347650;

extern void startup_sequence_step(void);
extern BootstrapTask* task_set_task(void* owner, void (*callback)(void));
extern BootstrapResult* arena_allocate_tracked(s32 size);
extern void* memset(void* dest, s32 value, u32 size);

void startup_task_make(void) {
    BootstrapResult* result;

    lbl_80347654 = task_set_task(task_layer4, startup_sequence_step);
    lbl_80347654->result = arena_allocate_tracked(sizeof(BootstrapResult));
    lbl_80347654->result->state = 0;
    result = lbl_80347654->result;
    lbl_80347650 = result;
    memset(result, 0, sizeof(BootstrapResult));
}

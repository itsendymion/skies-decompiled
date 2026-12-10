typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 state;
    u8 pad_01[0x247];
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x24];
    BootstrapResult* result;
} BootstrapTask;

extern void* task_layer4;
extern BootstrapTask* lbl_80347660;
extern BootstrapResult* lbl_8034765C;

extern void title_menu_step(void);
extern BootstrapTask* task_set_task(void* owner, void (*callback)(void));
extern BootstrapResult* arena_allocate_tracked(s32 size);
extern void* memset(void* dest, s32 value, u32 size);

void title_menu_make_task(void) {
    BootstrapResult* result;

    lbl_80347660 = task_set_task(task_layer4, title_menu_step);
    lbl_80347660->result = arena_allocate_tracked(sizeof(BootstrapResult));
    lbl_80347660->result->state = 0;
    result = lbl_80347660->result;
    lbl_8034765C = result;
    memset(result, 0, sizeof(BootstrapResult));
}

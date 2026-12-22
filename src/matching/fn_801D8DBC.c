typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BootstrapResult {
    u8 pad_00[0x244];
    u32 tick_count;
} BootstrapResult;

typedef struct BootstrapTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    BootstrapResult* result;
} BootstrapTask;

extern BootstrapTask* title_menu_task;
extern BootstrapResult* title_menu_state;

extern void title_menu_setup(void);
extern s32 title_menu_input(void);
extern void title_menu_draw_entries(void);

void title_menu_step(void) {
    BootstrapTask* task = title_menu_task;
    u16 run_cleanup = 1;

    switch (task->state_19) {
    case 0:
    case 0xfe:
        title_menu_setup();
        task->state_19 = 1;
        run_cleanup = 0;
        break;
    case 1:
    case 3:
    case 4:
        task->state_19 = 5;
        /* fallthrough */
    case 5:
        if (title_menu_input() >= 0) {
            task->state_19 = 8;
        }
        break;
    case 8:
    case 9:
        task->state_19 = 10;
        break;
    case 10:
        task->state_19 = 11;
        run_cleanup = 0;
        break;
    case 11:
    case 0xff:
        task->flags_18 |= 0x40;
        title_menu_task = 0;
        run_cleanup = 0;
        break;
    default:
        run_cleanup = 0;
        break;
    }

    if (run_cleanup == 1) {
        title_menu_draw_entries();
    }
    title_menu_state->tick_count++;
}

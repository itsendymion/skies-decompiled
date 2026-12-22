typedef unsigned char u8;

typedef struct BootstrapTask {
    u8 pad_00[0x19];
    u8 state;
} BootstrapTask;

extern BootstrapTask* title_menu_task;

void title_menu_request_end(void) {
    if (title_menu_task != 0) {
        title_menu_task->state = 10;
    }
}

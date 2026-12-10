typedef signed int s32;
typedef unsigned char u8;

typedef struct RouteTask RouteTask;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
};

extern void route_task_release(RouteTask* task);

/* "salexit" handler (lbl_802E2888): only tears the task down (states 0xFE/0xFF). */
void salexit_handler_task(RouteTask* task) {
    s32 state;

    state = task->state_19;
    switch (state) {
    case 0xFE:
    case 0xFF:
        route_task_release(task);
        break;
    }
}

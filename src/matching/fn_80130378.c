typedef unsigned char u8;
typedef int s32;

typedef void (*Fn80130378Callback)(void);

typedef struct ShipRankPanelCreateTaskState {
    u8 pad[0x24];
    u8 *bytes;
} ShipRankPanelCreateTaskState;

extern void *task_layer4;
extern ShipRankPanelCreateTaskState *ship_rank_panel;
extern void ship_rank_panel_task(void);

extern ShipRankPanelCreateTaskState *task_set_task(void *, Fn80130378Callback);
extern u8 *arena_allocate_tracked(s32);

/* Create the panel task (callback ship_rank_panel_task) under the root task and
   give it a 0xE8-byte payload, initially hidden (byte 0 = 1). */
void ship_rank_panel_create_task(void) {
    ship_rank_panel = task_set_task(task_layer4, ship_rank_panel_task);
    /* stored before the task pointer is null-tested (retail order) */
    ship_rank_panel->bytes = arena_allocate_tracked(0xE8);

    if (ship_rank_panel != 0) {
        ship_rank_panel->bytes[0] = 1;
    }
}

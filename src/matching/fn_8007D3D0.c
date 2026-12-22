typedef unsigned char u8;

typedef struct {
    u8 pad[0x19];
    u8 field_19;
} ByteFlagRecord;

extern void *task_layer4;
extern ByteFlagRecord *command_ring_task;
extern ByteFlagRecord *battle_skill_category_menu;
extern ByteFlagRecord *battle_refund_task;
extern ByteFlagRecord *battle_item_menu;
extern ByteFlagRecord *battle_category_menu;
extern ByteFlagRecord *battle_skill_menu;
extern ByteFlagRecord *battle_special_menu_running;
extern ByteFlagRecord *battle_category_menu_task;

ByteFlagRecord *task_set_task(void *arg0, void (*arg1)(void));
void battle_command_menu_task(void);

/* Spawns the battle command menu task battle_command_menu_task into command_ring_task and
   clears the other seven menu task pointers. Caller: battle_phase_command_entry. */
void battle_command_menu_open(void) {
    command_ring_task = task_set_task(task_layer4, battle_command_menu_task);
    if (command_ring_task == 0) {
        /* Retail hangs forever when the task cannot be allocated. */
        for (;;) {
        }
    }

    battle_skill_category_menu = 0;
    battle_category_menu = 0;
    battle_skill_menu = 0;
    battle_category_menu_task = 0;
    battle_refund_task = 0;
    battle_item_menu = 0;
    battle_special_menu_running = 0;
}

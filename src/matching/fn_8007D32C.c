typedef unsigned char u8;

typedef struct {
    u8 pad[0x19];
    u8 field_19;
} ByteFlagRecord;

extern ByteFlagRecord *command_ring_task;
extern ByteFlagRecord *battle_skill_category_menu;
extern ByteFlagRecord *battle_refund_task;
extern ByteFlagRecord *battle_item_menu;
extern ByteFlagRecord *battle_category_menu;
extern ByteFlagRecord *battle_skill_menu;
extern ByteFlagRecord *battle_special_menu_running;
extern ByteFlagRecord *battle_category_menu_task;

/* Moves each live battle menu task (command_ring_task down to battle_category_menu_task)
   to state 7, its finish state. */
void battle_menu_tasks_finish(void) {
    if (command_ring_task != 0) {
        command_ring_task->field_19 = 7;
    }
    if (battle_skill_category_menu != 0) {
        battle_skill_category_menu->field_19 = 7;
    }
    if (battle_refund_task != 0) {
        battle_refund_task->field_19 = 7;
    }
    if (battle_item_menu != 0) {
        battle_item_menu->field_19 = 7;
    }
    if (battle_category_menu != 0) {
        battle_category_menu->field_19 = 7;
    }
    if (battle_skill_menu != 0) {
        battle_skill_menu->field_19 = 7;
    }
    if (battle_special_menu_running != 0) {
        battle_special_menu_running->field_19 = 7;
    }
    if (battle_category_menu_task != 0) {
        battle_category_menu_task->field_19 = 7;
    }
}

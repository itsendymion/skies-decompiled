typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn8007C600Record {
    s32 state;
    u8 value;
    u8 pad_05;
    s16 field_06;
    u8 pad_08[0x18];
} Fn8007C600Record;

typedef struct Fn8007C600Object {
    u8 pad[0x19];
    u8 field_19;
} Fn8007C600Object;

extern s8 *battle_wheel_flags;
extern Fn8007C600Record battle_command_records[];
extern Fn8007C600Object *command_ring_task;
extern Fn8007C600Object *lbl_80347314;
extern Fn8007C600Object *battle_refund_task;
extern Fn8007C600Object *battle_category_menu;
extern Fn8007C600Object *battle_skill_menu;
extern Fn8007C600Object *battle_special_menu_running;
extern s32 battle_turn_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;

extern Fn8007C600Object *task_set_task(void *, void (*)(void));
extern void battle_special_menu_task(void);
extern void battle_slot_refund_pending_cost(void);
extern void battle_skill_category_menu_task(void);
extern void battle_menu_task_choose_category_entry(void);
extern void battle_skill_menu_task(void);
extern void battle_menu_tasks_finish(void);

void battle_menu_dispatch_mode(s32 index) {
    Fn8007C600Record *record;
    s32 current;

    if (battle_wheel_flags[index] == 0) {
        return;
    }
    current = battle_turn_slot;
    switch (index) {
    case 0:
    case 4:
        current_battle_phase_step = 3;
        battle_command_records[current].value = (u8)current;
        battle_command_records[current].field_06 = -1;
        break;
    case 6:
        if (battle_wheel_flags[6] == 2) {
            if (battle_special_menu_running == 0) {
                command_ring_task->field_19 = 4;
                battle_special_menu_running = task_set_task(command_ring_task, battle_special_menu_task);
            }
        } else {
            current_battle_phase = 2;
            current_battle_phase_step = 0;
            battle_menu_tasks_finish();
            record = &battle_command_records[0];
            record[0].state = 4;
            record[0].value = 0;
            record[0].field_06 = -1;
            record[1].state = 4;
            record[1].value = 1;
            record[1].field_06 = -1;
            record[2].state = 4;
            record[2].value = 2;
            record[2].field_06 = -1;
            record[3].state = 4;
            record[3].value = 3;
            record[3].field_06 = -1;
        }
        break;
    case 3:
        if (battle_refund_task == 0) {
            command_ring_task->field_19 = 5;
            battle_refund_task = task_set_task(command_ring_task, battle_slot_refund_pending_cost);
        }
        break;
    case 1:
        if (lbl_80347314 == 0) {
            command_ring_task->field_19 = 4;
            lbl_80347314 = task_set_task(command_ring_task, battle_skill_category_menu_task);
        }
        break;
    case 5:
        if (battle_category_menu == 0) {
            command_ring_task->field_19 = 4;
            battle_category_menu = task_set_task(command_ring_task, battle_menu_task_choose_category_entry);
        }
        break;
    case 2:
        if (battle_skill_menu == 0) {
            command_ring_task->field_19 = 4;
            battle_skill_menu = task_set_task(command_ring_task, battle_skill_menu_task);
        }
        break;
    }

    battle_command_records[battle_turn_slot].state = index;
}

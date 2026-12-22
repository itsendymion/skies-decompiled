typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleCommandStoreAndOpenCursorState {
    u8 pad_00[0x4];
    u8 selector_04;
    u8 pad_05[1];
    s16 value_06;
    u8 pad_08[0x18];
} BattleCommandStoreAndOpenCursorState;

typedef struct BattleCommandStoreAndOpenCursorObject {
    u8 pad_00[0x19];
    u8 field_19;
} BattleCommandStoreAndOpenCursorObject;

extern BattleCommandStoreAndOpenCursorState battle_command_records[];
extern s32 current_battle_phase_step;
extern BattleCommandStoreAndOpenCursorObject *battle_item_menu;
extern BattleCommandStoreAndOpenCursorObject *battle_refund_task;
extern BattleCommandStoreAndOpenCursorObject *battle_skill_category_menu;
extern BattleCommandStoreAndOpenCursorObject *battle_skill_menu;
extern BattleCommandStoreAndOpenCursorObject *battle_category_menu;
extern BattleCommandStoreAndOpenCursorObject *battle_special_menu_running;
extern s16 *party_spirit;
extern u8 magic_records[];

extern s32 battle_slot_pending_item_reservation(s32 index, s8 value, s32 type);
extern s32 battle_move_targeting_code(s32 index);
extern void battle_menu_task_finish(BattleCommandStoreAndOpenCursorObject *object);
extern void battle_item_menu_task(void);
extern void battle_slot_refund_pending_cost(void);
extern BattleCommandStoreAndOpenCursorObject *task_set_task(void *object, void (*callback)(void));

void battle_command_store_and_open_cursor(BattleCommandStoreAndOpenCursorObject *object, s32 index, s16 value, s32 type) {
    s32 state;
    s16 command;
    BattleCommandStoreAndOpenCursorObject *target;
    s32 slot;
    s32 mode;
    s32 offset;
    s8 callback_value;

    command = value;
    target = object;
    slot = index;
    mode = type;

    switch (mode) {
    case 8:
        callback_value = (s8)party_spirit[5];
        break;
    case 1:
    case 2:
        callback_value = (s8)magic_records[command * 0x30 + 0x19];
        break;
    case 5:
    default:
        callback_value = 0;
        break;
    }

    battle_slot_pending_item_reservation(slot, callback_value, mode);
    offset = slot << 5;
    *(s16 *)((u8 *)battle_command_records + offset + 6) = command;
    state = battle_move_targeting_code(slot);

    switch ((u8)state) {
    case 1:
        if (battle_item_menu == 0) {
            battle_item_menu = task_set_task(target, battle_item_menu_task);
            target->field_19 = 4;
        }
        return;
    case 3:
        if (battle_refund_task == 0) {
            battle_refund_task = task_set_task(target, battle_slot_refund_pending_cost);
            target->field_19 = 4;
        }
        return;
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
        *((u8 *)battle_command_records + offset + 4) = (u8)slot;
        switch (mode) {
        case 1:
            battle_menu_task_finish(battle_skill_category_menu);
            break;
        case 2:
            if (battle_skill_menu != 0) {
                battle_menu_task_finish(battle_skill_menu);
            }
            break;
        case 5:
            battle_menu_task_finish(battle_category_menu);
            break;
        case 8:
            if (battle_special_menu_running != 0) {
                battle_menu_task_finish(battle_special_menu_running);
            }
            break;
        }
        current_battle_phase_step = 3;
        return;
    }

    if ((u8)state >= 0x20 && (u8)state < 0x40) {
        if (battle_refund_task == 0) {
            battle_refund_task = task_set_task(target, battle_slot_refund_pending_cost);
            target->field_19 = 4;
        }
    }

    if ((u8)state >= 0x40 && (u8)state < 0x60) {
        current_battle_phase_step = 3;
        switch (mode) {
        case 1:
            battle_menu_task_finish(battle_skill_category_menu);
            break;
        case 2:
            if (battle_skill_menu != 0) {
                battle_menu_task_finish(battle_skill_menu);
            }
            break;
        case 5:
            battle_menu_task_finish(battle_category_menu);
            break;
        }
    }

    if ((u8)state >= 0x60 && (u8)state < 0xC8) {
        if (battle_item_menu == 0) {
            battle_item_menu = task_set_task(target, battle_item_menu_task);
            target->field_19 = 4;
        }
    }

    if ((u8)state >= 0xC8) {
        current_battle_phase_step = 3;
        switch (mode) {
        case 1:
            battle_menu_task_finish(battle_skill_category_menu);
            break;
        case 2:
            if (battle_skill_menu != 0) {
                battle_menu_task_finish(battle_skill_menu);
            }
            break;
        case 5:
            battle_menu_task_finish(battle_category_menu);
            break;
        }
    }
}


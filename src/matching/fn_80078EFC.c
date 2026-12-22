typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleItemMenuTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    struct BattleItemMenuTaskMenu *menu_24;
} BattleItemMenuTaskTask;

typedef struct BattleItemMenuTaskMenu {
    s8 count_00;
    u8 pad_01[2];
    s8 cursor_03;
    u8 pad_04[0x84];
} BattleItemMenuTaskMenu;

typedef struct BattleItemMenuTaskSlot {
    s32 kind_00;
    s8 target_04;
    u8 pad_05;
    s16 item_06;
    u8 pad_08[5];
    s8 pending_0D;
    u8 pad_0E[0x12];
} BattleItemMenuTaskSlot;

typedef struct BattleItemMenuTaskInput {
    u8 pad_00[8];
    u32 flags_08;
    u32 buttons_0C;
    u8 pad_10[0x14];
} BattleItemMenuTaskInput;

typedef struct BattleItemMenuTaskItem {
    u8 pad_00[0x14];
    s8 usable_14;
    u8 pad_15[0x0F];
} BattleItemMenuTaskItem;

typedef struct BattleItemMenuTaskRecord {
    u8 pad_00[0xFE];
    u8 uses_FE;
} BattleItemMenuTaskRecord;

typedef struct BattleItemMenuTaskStats {
    u8 pad_00[0x0A];
    s16 value_0A;
} BattleItemMenuTaskStats;

typedef struct BattleItemMenuTaskOwner {
    u8 pad_00[0x19];
    u8 state_19;
} BattleItemMenuTaskOwner;

extern BattleItemMenuTaskSlot battle_command_records[];
extern BattleItemMenuTaskRecord *battle_members[];
extern BattleItemMenuTaskInput pad_inputs[];
extern u8 game_progress[];
extern BattleItemMenuTaskItem item_records[];
extern s8 battle_item_targets[4];
extern s8 battle_item_target_flags[4];
extern BattleItemMenuTaskOwner *battle_skill_menu;
extern BattleItemMenuTaskOwner *battle_category_menu;
extern s32 battle_item_menu;
extern BattleItemMenuTaskOwner *battle_skill_category_menu;
extern s32 battle_party_left_to_act;
extern s32 battle_previous_selected_slot;
extern s32 battle_turn_slot;
extern s32 current_battle_phase_step;
extern BattleItemMenuTaskStats *party_spirit;
extern s32 active_pad_index;

extern void battle_id_table_add(s16 item);
extern s32 battle_slot_is_able(s8 index);
extern s32 battle_slot_party_screen_index(s32 index);
extern void battle_menu_task_finish(void *object);
extern void *arena_allocate_tracked(u32 size);
extern u8 *sound_effect_play(s32 priority, s8 index, s8 variant);

static inline s32 collect_members(void)
{
    s32 i;
    s32 count;

    battle_item_target_flags[0] = -1;
    battle_item_target_flags[1] = -1;
    battle_item_target_flags[2] = -1;
    battle_item_target_flags[3] = -1;
    i = 0;
    count = 0;
    do {
        if ((s8)game_progress[i + 0x328] != -1) {
            battle_item_targets[count++] = i;
        }
        i++;
    } while (i <= 3);
    return count;
}

static inline void refund(s32 index)
{
    s8 pending;
    s16 item;
    BattleItemMenuTaskItem *entry;

    pending = battle_command_records[index].pending_0D;
    if (pending <= 0) {
        return;
    }
    switch (battle_command_records[battle_turn_slot].kind_00) {
    case 5:
        item = battle_command_records[battle_turn_slot].item_06;
        if (item != -1) {
            entry = &item_records[item - 0xF0];
            if (entry->usable_14 != 0) {
                battle_id_table_add(item);
            }
        }
        break;
    case 1:
        battle_members[index]->uses_FE++;
        /* fall through */
    case 2:
    case 8:
        party_spirit->value_0A += pending;
        break;
    }
    battle_command_records[index].pending_0D = 0;
}

static inline void finish(BattleItemMenuTaskTask *task)
{
    s32 i;
    s32 ok;

    ok = 1;
    for (i = battle_turn_slot; i <= 3; i++) {
        /* Retail re-arms the flag on the last slot (cmpwi/bne/li before the call). */
        if (i == 3) {
            ok = 1;
        }
        if (battle_slot_is_able((s8)i) != 0) {
            ok = 0;
            break;
        }
    }
    battle_party_left_to_act = ok;
    task->flags_18 |= 0x40;
    battle_item_menu = 0;
}

void battle_item_menu_task(BattleItemMenuTaskTask *task)
{
    BattleItemMenuTaskMenu *menu;
    s32 index;
    s32 kind;
    u32 flags;

    index = battle_turn_slot;
    kind = battle_command_records[index].kind_00;
    switch (task->state_19) {
    case 0:
        battle_party_left_to_act = 1;
        task->state_19 = 2;
        menu = arena_allocate_tracked(0x88);
        task->menu_24 = menu;
        menu->count_00 = collect_members();
        menu->cursor_03 = battle_slot_party_screen_index(index);
        break;
    case 2:
        menu = task->menu_24;
        if (menu->count_00 > 1) {
            if (pad_inputs[active_pad_index].buttons_0C & 8) {
                menu->cursor_03--;
                sound_effect_play(0, 1, 0);
            }
            if (pad_inputs[active_pad_index].buttons_0C & 4) {
                menu->cursor_03++;
                sound_effect_play(0, 1, 0);
            }
        }
        if (menu->cursor_03 < 0) {
            menu->cursor_03 = menu->count_00 - 1;
        }
        if (menu->cursor_03 >= menu->count_00) {
            menu->cursor_03 = 0;
        }
        battle_previous_selected_slot = battle_item_targets[menu->cursor_03];
        flags = pad_inputs[active_pad_index].flags_08;
        if (flags & 0x100) {
            switch (kind) {
            case 1:
                battle_menu_task_finish(battle_skill_category_menu);
                break;
            case 5:
                battle_menu_task_finish(battle_category_menu);
                break;
            case 2:
                if (battle_skill_menu != 0) {
                    battle_menu_task_finish(battle_skill_menu);
                }
                break;
            }
            battle_previous_selected_slot = -1;
            current_battle_phase_step = 3;
            battle_command_records[index].target_04 = battle_item_targets[menu->cursor_03];
            battle_menu_task_finish(task);
            sound_effect_play(0, 1, 2);
            break;
        }
        if (flags & 0x200) {
            switch (kind) {
            case 1:
                refund(index);
                battle_skill_category_menu->state_19 = 2;
                break;
            case 5:
                refund(index);
                battle_category_menu->state_19 = 3;
                break;
            case 2:
                refund(index);
                battle_skill_menu->state_19 = 2;
                break;
            }
            battle_previous_selected_slot = -1;
            finish(task);
        }
        break;
    case 7:
        finish(task);
        break;
    }
}

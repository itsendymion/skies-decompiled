typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleSlotRefundPendingCostRecord {
    s32 type;
    u8 selected;
    u8 pad_05;
    s16 value;
    u8 pad_08[5];
    s8 amount_0D;
    u8 pad_0E[6];
    s8 choice_14;
    u8 pad_15[3];
    s8 choice_18;
    u8 pad_19[3];
    s8 choice_1C;
    u8 pad_1D[3];
} BattleSlotRefundPendingCostRecord;

typedef struct BattleSlotRefundPendingCostObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *data_24;
} BattleSlotRefundPendingCostObject;

typedef struct BattleSlotRefundPendingCostData {
    s8 count;
    u8 pad_01[2];
    s8 selected;
    u8 pad_04[0x84];
} BattleSlotRefundPendingCostData;

typedef struct BattleSlotRefundPendingCostInput {
    u8 pad_00[8];
    u32 flags_08;
    u32 direction_flags_0C;
    u8 pad_10[0x14];
} BattleSlotRefundPendingCostInput;

typedef struct BattleSlotRefundPendingCostPlayer {
    u8 pad_00[0xAE];
    s16 flags_AE;
    u8 pad_B0[0x4E];
    u8 count_FE;
} BattleSlotRefundPendingCostPlayer;

typedef struct BattleSlotRefundPendingCostItem {
    u8 pad_00[0x14];
    s8 active_14;
    u8 pad_15[0x0F];
} BattleSlotRefundPendingCostItem;

typedef struct BattleSlotRefundPendingCostShared {
    u8 pad_00[0x0A];
    s16 amount_0A;
} BattleSlotRefundPendingCostShared;

extern BattleSlotRefundPendingCostRecord battle_command_records[];
extern BattleSlotRefundPendingCostPlayer *battle_members[];
extern BattleSlotRefundPendingCostInput pad_inputs[];
extern const BattleSlotRefundPendingCostItem item_records[];
extern s8 battle_item_target_flags[8];
extern s32 battle_party_left_to_act;
extern s32 battle_previous_selected_slot;
extern s32 battle_turn_slot;
extern s32 current_battle_phase_step;
extern BattleSlotRefundPendingCostObject *battle_skill_menu;
extern BattleSlotRefundPendingCostObject *battle_category_menu;
extern BattleSlotRefundPendingCostObject *battle_refund_task;
extern BattleSlotRefundPendingCostObject *battle_skill_category_menu;
extern BattleSlotRefundPendingCostObject *command_ring_task;
extern BattleSlotRefundPendingCostShared *party_spirit;
extern s32 active_pad_index;

extern s32 battle_slot_is_able(s8 index);
extern void battle_id_table_add(s16 value);
extern void battle_menu_task_finish(BattleSlotRefundPendingCostObject *object);
extern void *arena_allocate_tracked(s32 size);
extern void sound_effect_play(s32 first, s32 second, s32 third);

/* Refunds the acting slot's positive pending cost (item, uses and shared budget) and clears it. */
static inline void release_pending(s32 index)
{
    s8 pending;
    s16 resource;
    const BattleSlotRefundPendingCostItem *entry;

    pending = battle_command_records[index].amount_0D;
    if (pending <= 0) {
        return;
    }
    switch (battle_command_records[battle_turn_slot].type) {
    case 5:
        resource = battle_command_records[battle_turn_slot].value;
        if (resource != -1) {
            entry = &item_records[resource - 0xF0];
            if (entry->active_14 != 0) {
                battle_id_table_add(resource);
            }
        }
        break;
    case 1:
        battle_members[index]->count_FE++;
    case 2:
    case 8:
        party_spirit->amount_0A += pending;
        break;
    }
    battle_command_records[index].amount_0D = 0;
}

/* Clears the target list and appends every active enemy slot 4..11. */
static inline s32 collect_targets(void)
{
    s32 i;
    s32 count;

    for (i = 0; i < 8; i++) {
        battle_item_target_flags[i] = -1;
    }
    i = 4;
    count = 0;
    for (; i <= 11; i++) {
        if (battle_slot_is_able((s8)i) != 0) {
            battle_item_target_flags[count++] = (s8)i;
        }
    }
    return count;
}

/* Returns the list position of the remembered target, or 0 when it is no longer listed. */
static inline s32 find_target(s32 target)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (battle_item_target_flags[i] == target) {
            return i;
        }
    }
    return 0;
}

/* Publishes whether any player slot from index through 3 is still active and closes the menu. */
static inline void finish_menu(BattleSlotRefundPendingCostObject *object, s32 index)
{
    s32 available;

    available = 1;
    for (; index <= 3; index++) {
        if (index == 3) {
            available = 1;
        }
        if (battle_slot_is_able((s8)index) != 0) {
            available = 0;
            break;
        }
    }
    battle_party_left_to_act = available;
    object->flags_18 |= 0x40;
    battle_refund_task = 0;
}

void battle_slot_refund_pending_cost(BattleSlotRefundPendingCostObject *object) {
    s32 current;
    BattleSlotRefundPendingCostData *data;
    s32 type;
    s32 choice;
    s32 index;
    u32 flags;

    current = battle_turn_slot;
    type = battle_command_records[current].type;

    switch (object->state_19) {
    case 0:
        battle_party_left_to_act = 1;
        object->state_19 = 2;
        data = arena_allocate_tracked(0x88);
        object->data_24 = data;

        data->count = (s8)collect_targets();

        switch (type) {
        case 1:
        case 2:
            choice = battle_command_records[current].choice_18;
            break;
        case 5:
            choice = battle_command_records[current].choice_1C;
            break;
        case 4:
        default:
            choice = battle_command_records[current].choice_14;
            break;
        }

        index = find_target(choice);
        data->selected = (s8)index;
        break;

    case 2:
        data = object->data_24;
        if (data->count > 1) {
            if ((pad_inputs[active_pad_index].direction_flags_0C & 8) != 0) {
                sound_effect_play(0, 1, 0);
                data->selected--;
            }
            if ((pad_inputs[active_pad_index].direction_flags_0C & 4) != 0) {
                sound_effect_play(0, 1, 0);
                data->selected++;
            }
        }
        if (data->selected < 0) {
            data->selected = data->count - 1;
        }
        if (data->selected >= data->count) {
            data->selected = 0;
        }

        battle_previous_selected_slot = battle_item_target_flags[data->selected];
        flags = pad_inputs[active_pad_index].flags_08;
        if ((flags & 0x100) != 0) {
            switch (type) {
            case 3:
                if ((battle_members[current]->flags_AE & 0x40) != 0) {
                    battle_command_records[current].value = 0;
                } else {
                    battle_command_records[current].value = 1;
                }
                break;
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
            current_battle_phase_step = 3;
            battle_command_records[current].selected = battle_item_target_flags[data->selected];
            battle_previous_selected_slot = -1;
            battle_menu_task_finish(object);
            sound_effect_play(0, 1, 2);
            break;
        }

        if ((flags & 0x200) == 0) {
            break;
        }

        switch (type) {
        case 3:
            command_ring_task->state_19 = 2;
            break;
        case 1:
            battle_skill_category_menu->state_19 = 2;
            release_pending(current);
            break;
        case 5:
            battle_category_menu->state_19 = 3;
            release_pending(current);
            break;
        case 2:
            battle_skill_menu->state_19 = 2;
            release_pending(current);
            break;
        }

        battle_previous_selected_slot = -1;
        finish_menu(object, battle_turn_slot);
        break;

    case 7:
        finish_menu(object, current);
        break;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePhaseAfterActionSlot {
    u8 pad_00[4];
    u8 field_04;
    u8 pad_05[3];
    s8 field_08;
    u8 pad_09[4];
    u8 field_0D;
    u8 pad_0E[2];
} BattlePhaseAfterActionSlot;

typedef struct BattlePhaseAfterActionState {
    u8 pad_00[8];
    s8 field_08;
    u8 pad_09[0x17];
} BattlePhaseAfterActionState;

typedef struct BattlePhaseAfterActionRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0xDE];
    u8 field_FE;
    u8 field_FF;
} BattlePhaseAfterActionRecord;

typedef struct BattlePhaseAfterActionInner {
    u8 pad_00[4];
    u32 flags_04;
} BattlePhaseAfterActionInner;

typedef struct BattlePhaseAfterActionObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0xB];
    BattlePhaseAfterActionInner *inner_24;
} BattlePhaseAfterActionObject;

extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern s8 acting_battle_slot;
extern s8 battle_turn_index;
extern s16 battle_turn_wait_bits;
extern s16 battle_step_wait_bits;
extern s16 battle_slot_wait_bits;
extern u8 battle_turn_order[];
extern BattlePhaseAfterActionState battle_command_records[];
extern BattlePhaseAfterActionObject *battle_piece_tasks[];
extern BattlePhaseAfterActionSlot battle_slots[];
extern BattlePhaseAfterActionRecord *battle_members[];

extern s32 battle_resources_ready(void);
extern s32 battle_resources_finish_cleanup(void);
extern s32 battle_slot_is_able(s8 index);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_slot_pick_idle_state(s16 index, s32 mode);
extern void battle_board_restore_footprint(s32 index);

void battle_phase_after_action(void) {
    s32 i;
    s32 active;
    BattlePhaseAfterActionRecord *record;
    BattlePhaseAfterActionObject *object;
    u8 value;

    switch (current_battle_phase_step) {
    case 0:
        if (battle_slot_wait_bits != 0) return;
        if (battle_step_wait_bits != 0) return;
        if (battle_turn_wait_bits != 0) return;
        if (battle_resources_ready() != 1) return;

        for (i = 0; i <= 0xB; i++) {
            if (battle_slot_is_able((s8)i) != 0) {
                battle_slots[i].field_04 = (u8)i;
                battle_slots[i].field_0D = (u8)i;
                battle_slot_update_low_value_flag((s8)i);
                battle_slot_pick_idle_state((s16)i, 0);
                battle_slots[i].field_08 = -1;
                battle_command_records[i].field_08 = -1;
                record = battle_members[i];
                value = record->field_FE;
                if ((s8)value > (s8)record->field_FF) {
                    record->field_FE = record->field_FF;
                }
            }
        }
        battle_resources_finish_cleanup();
        current_battle_phase_step = 1;
        break;
    default:
        break;
    }

    for (active = i = 0; i <= 3; i++) {
        if (battle_slot_is_able((s8)i) != 0) {
            active = 1;
            break;
        }
    }
    for (i = 4; i <= 0xB; i++) {
        if (battle_slot_is_able((s8)i) != 0) {
            active += 2;
            break;
        }
    }

    switch (active) {
    case 2:
        object = battle_piece_tasks[acting_battle_slot];
        if (object != 0) {
            if ((object->inner_24->flags_04 & 0x10) != 0) {
                current_battle_phase = 9;
                current_battle_phase_step = 0;
                return;
            }
            current_battle_phase = 8;
            current_battle_phase_step = 0;
            return;
        }
        current_battle_phase = 8;
        current_battle_phase_step = 0;
        return;
    case 1:
        current_battle_phase = 7;
        current_battle_phase_step = 0;
        return;
    default:
        break;
    }

    record = battle_members[acting_battle_slot];
    if (record != 0 && (record->flags_1C & 0x100) == 0) {
        object = battle_piece_tasks[acting_battle_slot];
        if ((object->inner_24->flags_04 & 0x10) != 0) {
            if (acting_battle_slot <= 3) {
                current_battle_phase = 9;
                current_battle_phase_step = 0;
                return;
            }
            battle_board_restore_footprint(acting_battle_slot);
            battle_piece_tasks[acting_battle_slot]->flags_18 |= 0x40;
            battle_piece_tasks[acting_battle_slot] = 0;
            for (i = 4; i <= 0xB; i++) {
                if (battle_slot_is_able((s8)i) != 0) {
                    break;
                }
            }
            current_battle_phase = 7;
            current_battle_phase_step = 0;
        }
    }

    battle_turn_index++;
    if (battle_turn_index >= 0xC) {
        current_battle_phase = 6;
        current_battle_phase_step = 0;
        return;
    }
    if ((s8)battle_turn_order[battle_turn_index] == -1) {
        current_battle_phase = 6;
        current_battle_phase_step = 0;
        return;
    }
    current_battle_phase = 3;
    current_battle_phase_step = 0;

}

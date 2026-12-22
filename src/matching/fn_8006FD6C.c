typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RecordValues {
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    s16 v4;
    s16 v5;
    s16 v6;
    s16 v7;
    s16 v8;
    s16 v9;
    s16 v10;
    s16 v11;
    s16 v12;
    s16 v13;
    s16 v14;
    s16 v15;
} RecordValues;

typedef union RecordFlags {
    u32 raw;
    struct {
        u32 pad_80000000_08000000 : 6;
        u32 transient_02000000 : 1;
        u32 pad_01000000 : 1;
        u32 inactive_00800000 : 1;
        u32 pad_00400000_00080000 : 4;
        u32 bonus_00040000 : 1;
        u32 pad_00020000_00008000 : 3;
        u32 countdown_00004000 : 1;
        u32 pad_00002000_00001000 : 2;
        u32 random_state_00000C00 : 2;
        u32 pad_00000200_00000100 : 2;
        u32 charge_00000080 : 1;
        u32 transient_00000040 : 1;
        u32 pad_00000020 : 1;
        u32 transient_00000010 : 1;
        u32 transient_00000008 : 1;
        u32 transient_00000004 : 1;
        u32 active_00000002 : 1;
        u32 transient_00000001 : 1;
    } bits;
} RecordFlags;

typedef struct SlotRecord {
    s16 count_00;
    u8 pad_02[2];
    s8 countdown_04;
    u8 pad_05[3];
    s16 value_08;
    s16 value_0A;
    u8 pad_0C[8];
    s32 current_14;
    s32 limit_18;
    RecordFlags flags_1C;
    u8 pad_20[0x20];
    RecordValues values_40;
    u8 pad_60[0x54];
    s16 state_B4;
    u8 pad_B6[0x12];
    RecordValues saved_C8;
    u8 pad_E8[0x22];
    s16 additive_10A;
    u8 pad_10C[4];
    void* owner_110;
} SlotRecord;

typedef struct RuntimeState {
    u8 pad_00[0x38];
    s32 value_38;
    s32 value_3C;
} RuntimeState;

typedef struct RuntimeObject {
    void (*callback_00)(void);
    u8 pad_04[0x14];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    RuntimeState* state_24;
} RuntimeObject;

typedef struct ConfigRecord {
    u8 pad_00[0x3E];
    s16 value_3E;
    u8 pad_40[0x1C];
} ConfigRecord;

typedef struct SelectionRow {
    s32 state_00;
    u8 value_04;
    u8 pad_05;
    s16 index_06;
    u8 pad_08[5];
    u8 field_0D;
    u8 field_0E;
    u8 pad_0F[0x11];
} SelectionRow;

typedef struct ParallelRow {
    u8 pad_00[4];
    u8 value_04;
    u8 pad_05[3];
    s8 index_08;
    u8 pad_09[7];
} ParallelRow;

typedef struct SharedTotals {
    u8 pad_00[8];
    s16 value_08;
    s16 value_0A;
} SharedTotals;

extern SlotRecord* battle_members[];
extern RuntimeObject* battle_piece_tasks[];
extern ConfigRecord game_progress[];
extern SelectionRow battle_command_records[];
extern ParallelRow battle_slots[];
extern s16 battle_slot_characters[];

extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern u8 battle_round_counter;
extern s32 battle_previous_selected_slot;
extern s32 battle_selected_slot;
extern s32 battle_turn_slot;
extern s32 battle_initiative;
extern RuntimeObject* battle_helper_task;
extern s16 battle_turn_wait_bits;
extern s16 battle_step_wait_bits;
extern s16 battle_slot_wait_bits;
extern SharedTotals* party_spirit;
extern s32 battle_upkeep_timer;
extern s32 battle_upkeep_slots;

extern s32 battle_resources_ready(void);
extern s32 battle_slot_is_able(s8 index);
extern void battle_effect_apply_to_slot(s16 index, s16 arg1, s16 arg2);
extern s32 game_rand(void);
extern void battle_slot_update_low_value_flag(s16 index);
extern s32 battle_party_any_flagged_for_target(void);
extern void battle_spirit_recover_end_of_round(void);
extern void battle_slot_pick_idle_state(s16 index, s32 mode);
extern s32 battle_slot_readiness_filter(s32 index, s32 mode);
extern void battle_slot_state_change(s16 index, s32 value);
extern void battle_board_restore_footprint(s32 index);
extern void battle_slot_task_state13_then_release(void);

static inline s32 clamp_sum(s32 limit, s32 current, s32 delta)
{
    current += delta;
    return current > limit ? limit : current;
}

void battle_phase_upkeep(void)
{
    s32 index;
    s32 slot;
    SlotRecord** record_cursor;
    RuntimeObject** object_cursor;
    ConfigRecord* config;

    if (battle_slot_wait_bits != 0) {
        return;
    }
    if (battle_resources_ready() != 1) {
        return;
    }

    switch (current_battle_phase_step) {
    case 0: {
        s32 value;

        battle_initiative = 1;
        battle_upkeep_slots = 0;
        for (slot = 0; slot <= 11; slot++) {
            SlotRecord* record = battle_members[slot];

            if (battle_slot_is_able((s8)slot) != 0) {
                battle_piece_tasks[slot]->state_24->value_38 = 0;
                battle_piece_tasks[slot]->state_24->value_3C = 0;

                {
                    s32 count;

                    if ((record->flags_1C.raw & 0x40000) != 0 &&
                        (count = record->count_00) >= 1) {
                        count += record->current_14;
                        if (count > record->limit_18) {
                            count = record->limit_18;
                        }
                        record->current_14 = count;
                    }
                }

                {
                    value = record->additive_10A + record->current_14;
                    if (value > record->limit_18) {
                        value = record->limit_18;
                    }
                    record->current_14 = value;
                }

                if ((record->flags_1C.raw & 0x80) != 0 &&
                    (record->flags_1C.raw & 0x6100) == 0) {
                    s16 cost;
                    RuntimeState* state;
                    if (slot <= 3) {
                        cost = game_progress[slot].value_3E * 2;
                    } else {
                        cost = *(s16*)((u8*)record->owner_110 + 0x60) * 2;
                    }
                    state = battle_piece_tasks[slot]->state_24;
                    state->value_3C = cost;
                    if (record->current_14 - state->value_3C <= 0) {
                        battle_upkeep_slots |= 1 << slot;
                    } else {
                        battle_effect_apply_to_slot((s16)slot, 0, 0);
                    }
                }

                if ((record->flags_1C.raw & 0x800) != 0 &&
                    (game_rand() % 100) < 25) {
                    record->flags_1C.raw &= 0xFFFFF3FF;
                }

                if ((record->flags_1C.raw & 0x4000) != 0) {
                    record->countdown_04--;
                    if (record->countdown_04 <= 0) {
                        record->flags_1C.raw &= 0xFFFFBFFF;
                    }
                }

                record->flags_1C.raw &= 0xFFFFFFFE;
                if ((record->flags_1C.raw & 2) != 0 ||
                    (record->flags_1C.raw & 0x800000) != 0) {
                    record->flags_1C.raw &= 0xFFFFFFFD;
                    record->flags_1C.raw &= 0xFF7FFFFF;
                    if (record->value_08 != 0 || record->value_0A != 0) {
                        record->value_08 -= record->value_0A;
                        record->value_0A = 0;
                        record->state_B4 = 1;
                    }
                }

                record->flags_1C.raw &= 0xFDFFFFFF;
                record->flags_1C.raw &= 0xFFFFFFFB;
                record->flags_1C.raw &= 0xFFFFFFF7;
                record->flags_1C.raw &= 0xFFFFFFEF;
                record->flags_1C.raw &= 0xFFFFFFBF;

                record->values_40.v0 = record->saved_C8.v0;
                record->values_40.v1 = record->saved_C8.v1;
                record->values_40.v2 = record->saved_C8.v2;
                record->values_40.v3 = record->saved_C8.v3;
                record->values_40.v4 = record->saved_C8.v4;
                record->values_40.v5 = record->saved_C8.v5;
                record->values_40.v6 = record->saved_C8.v6;
                record->values_40.v7 = record->saved_C8.v7;
                record->values_40.v8 = record->saved_C8.v8;
                record->values_40.v9 = record->saved_C8.v9;
                record->values_40.v10 = record->saved_C8.v10;
                record->values_40.v11 = record->saved_C8.v11;
                record->values_40.v12 = record->saved_C8.v12;
                record->values_40.v13 = record->saved_C8.v13;
                record->values_40.v14 = record->saved_C8.v14;
                record->values_40.v15 = record->saved_C8.v15;
                battle_slot_update_low_value_flag((s16)slot);
            }

            if (record != 0) {
                record->flags_1C.raw &= 0xFFFFFFF7;
            }
        }

        if (battle_party_any_flagged_for_target() != 0) {
            party_spirit->value_08 = 0;
            party_spirit->value_0A = 0;
        } else {
            battle_spirit_recover_end_of_round();
        }
        current_battle_phase_step = 50;
        break;
    }

    case 50:
        for (index = 0; index <= 11; index++) {
            if (battle_slot_is_able((s8)index) != 0) {
                battle_slot_pick_idle_state((s16)index, 0);
            }
        }
        current_battle_phase_step = 51;
        break;

    case 51:
        for (index = 0; index <= 11; index++) {
            if (battle_slot_is_able((s8)index) != 0 &&
                battle_slot_readiness_filter((s16)index, 0) == 0) {
                break;
            }
        }
        if (battle_upkeep_slots != 0) {
            current_battle_phase_step = 10;
        } else {
            current_battle_phase_step = 1;
        }
        break;

    case 1: {
        s32 active_groups;

        if (battle_step_wait_bits != 0) {
            break;
        }
        index = 0;
        active_groups = 0;
        do {
            if (battle_slot_is_able((s8)index) != 0) {
                active_groups = 1;
                break;
            }
            index++;
        } while (index <= 3);
        for (index = 4; index <= 11; index++) {
            if (battle_slot_is_able((s8)index) != 0) {
                active_groups += 2;
                break;
            }
        }

        switch (active_groups) {
        case 0:
        case 2:
            if (battle_helper_task != 0) {
                battle_helper_task->state_19 = 0xFF;
            }
            current_battle_phase = 8;
            current_battle_phase_step = 0;
            return;
        case 1:
            if (battle_helper_task != 0) {
                battle_helper_task->state_19 = 0xFF;
            }
            current_battle_phase = 7;
            current_battle_phase_step = 0;
            return;
        default: {
            battle_round_counter++;
            battle_previous_selected_slot = -1;
            {
                index = 0;
                do {
                    battle_command_records[index].state_00 = -1;
                    battle_command_records[index].value_04 = (u8)index;
                    battle_command_records[index].index_06 = -1;
                    battle_command_records[index].field_0D = 0;
                    battle_command_records[index].field_0E = 0;
                    battle_slots[index].value_04 = (u8)index;
                    battle_slots[index].index_08 = -1;
                    index++;
                } while (index < 12);
            }
            current_battle_phase = 2;
            current_battle_phase_step = 0;

            index = 0;
            do {
                if (battle_slot_is_able((s8)index) != 0 &&
                    ((battle_members[index]->flags_1C.raw & 0x6D00) == 0)) {
                    battle_turn_slot = index;
                    battle_selected_slot = index;
                    current_battle_phase = 1;
                    current_battle_phase_step = 0;
                    break;
                }
                index++;
            } while (index <= 3);
            break;
        }
        }
        break;
    }

    case 10:
        if (battle_slot_wait_bits == 0) {
            for (index = 0; index <= 11; index++) {
                if ((battle_upkeep_slots & (1 << index)) != 0) {
                    battle_effect_apply_to_slot((s16)index, 0, 0);
                    battle_slot_state_change((s16)index, 14);
                }
            }
            current_battle_phase_step = 11;
        }
        break;

    case 11: {
        if (battle_slot_wait_bits != 0) {
            break;
        }
        for (index = 0; index <= 11; index++) {
            u32 bit = 1 << index;
            s32 selected = battle_upkeep_slots;
            selected &= bit;
            selected = (u32)(-selected | selected) >> 31;
            if (selected != 0) {
                if (battle_slot_readiness_filter(index, 14) == 0) {
                    break;
                }
                battle_upkeep_slots &= ~bit;
                if (index >= 4) {
                    RuntimeObject* object;
                    battle_board_restore_footprint(index);
                    object = battle_piece_tasks[index];
                    object->flags_18 |= 0x40;
                    battle_piece_tasks[index] = 0;
                } else {
                    battle_piece_tasks[index]->callback_00 = battle_slot_task_state13_then_release;
                    battle_piece_tasks[index]->state_19 = 0;
                }
                battle_slot_characters[index] = -2;
                battle_turn_wait_bits &= ~bit;
            }
        }
        current_battle_phase_step = 1;
        break;
    }

    case 100:
        for (index = 4; index <= 11; index++) {
            if (battle_slot_is_able((s8)index) != 0) {
                battle_slot_pick_idle_state((s16)index, 0);
            }
        }
        battle_upkeep_timer = 100;
        current_battle_phase_step = 101;
        break;

    case 101:
        if (battle_upkeep_timer-- <= 0) {
            current_battle_phase = 8;
            current_battle_phase_step = 0;
        }
        break;
    }
}

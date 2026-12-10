typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct State {
    s32 state_00;
    s8 index_04;
    u8 pad_05;
    s16 value_06;
    u8 pad_08[8];
    s32 prior_state_10;
    s8 prior_index_14;
    u8 pad_15;
    s16 prior_value_16;
    u8 pad_18[2];
    s16 alt_value_1A;
    s8 alt_index_1C;
    u8 pad_1D[3];
} State;

typedef struct Record {
    u8 pad_000[0x10];
    s32 flags_010;
    u8 pad_014[8];
    s32 flags_01C;
    s32 source_flags_020;
    s16 current_024;
    s16 previous_026;
    u8 pad_028[0x18];
    s16 values_040[16];
    u8 pad_060[0x28];
    s16 weight_088;
    u8 pad_08A[0x74];
    u8 counter_0FE;
    u8 pad_0FF[0x0B];
    s16 restore_10A;
} Record;

typedef struct ObjectPayload {
    u8 pad_00[2];
    s16 type_02;
} ObjectPayload;

typedef struct Object {
    u8 pad_00[0x24];
    ObjectPayload *payload_24;
} Object;

typedef struct Candidate {
    s8 index_00;
    u8 pad_01[3];
    s32 key_04;
    u8 pad_08[4];
} Candidate;

typedef struct TypeRow {
    u8 pad_00[0x30];
    u8 flags_30;
    s8 flags_31;
    u8 flags_32;
    u8 pad_33[0x29];
} TypeRow;

typedef struct ValueRow {
    u8 pad_00[0x14];
    s8 enabled_14;
    u8 pad_15[0x0F];
} ValueRow;

extern State battle_command_records[12];
extern Record *battle_members[12];
extern Object *battle_piece_tasks[12];
extern Candidate turn_order_candidates[12];
extern s8 battle_turn_order[12];
extern TypeRow game_progress[];
extern ValueRow item_records[];
extern u8 party_derived_stats[];
extern s32 battle_selected_slot;
extern u8 battle_turn_index;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern s32 battle_initiative;

extern s32 battle_state_word_68_is_zero(void);
extern s32 battle_slot_is_able(s8 index);
extern s32 battle_ai_assign_enemy_command(s32 index);
extern s32 battle_command_goes_first_class(s32 index);
extern u32 game_rand(void);
extern void battle_id_table_add(s16 value);
extern void game_qsort(void *table, u32 count, u32 width,
                        s32 (*compare)(s32 *, s32 *));
extern s32 sort_compare_second_word(s32 *left, s32 *right);

void battle_phase_build_turn_order(void) {
    State *list_states;
    s32 count;
    s32 index;
    s32 i;
    s32 j;
    s32 lower;
    s32 upper;
    s32 total;
    s32 linked;
    Record *actor;
    s32 slot;
    State *state;
    Candidate *candidate;
    TypeRow *row;
    ValueRow *item;
    s16 value;

    if (battle_state_word_68_is_zero() == 0) {
        return;
    }

    battle_selected_slot = (s8)party_derived_stats[0x2D4];
    if (battle_command_records[0].state_00 == 8) {
        battle_initiative = 2;
    }

    if (battle_initiative != 2) {
        for (i = 4; i <= 11; i++) {
            if (battle_slot_is_able(i) != 0 && (battle_members[i]->flags_01C & 0x6500) == 0) {
                battle_command_records[i].state_00 = battle_ai_assign_enemy_command(i);
            }
        }
    } else {
        i = 4;
        do {
            battle_command_records[i].state_00 = 3;
            i++;
        } while (i <= 11);
    }

    for (i = 0; i <= 11; i++) {
        if (battle_slot_is_able(i) != 0) {
            battle_members[i]->flags_010 &= 0xFFFD1EFC;
            battle_members[i]->previous_026 = battle_members[i]->current_024;
            battle_members[i]->current_024 = 0;
        }
    }

    for (slot = 0; slot < 12; slot++) {
        actor = battle_members[slot];
        state = &battle_command_records[slot];
        if (actor == 0) {
            continue;
        }
        if ((actor->flags_01C & 0x800) != 0 && battle_command_records[0].state_00 != 8) {
            state->state_00 = 3;
        }
        if (slot <= 3) {
            actor->flags_01C &= 0xFFFCFFB3;
            if (actor->source_flags_020 & 0x8) battle_members[slot]->flags_01C |= 0x8;
            if (actor->source_flags_020 & 0x10000) battle_members[slot]->flags_01C |= 0x10000;
            if (actor->source_flags_020 & 0x4) battle_members[slot]->flags_01C |= 0x4;
            if (actor->source_flags_020 & 0x10) battle_members[slot]->flags_01C |= 0x10;
            if (actor->source_flags_020 & 0x40) {
                battle_members[slot]->flags_01C |= 0x40;
                for (j = 0; j < 16; j++) {
                    actor->values_040[j] = 0;
                }
            }
            if (actor->source_flags_020 & 0x40000) {
                battle_members[slot]->flags_01C |= 0x40000;
                *(s16 *)actor = actor->restore_10A;
            }
            if (actor->source_flags_020 & 0x20000) battle_members[slot]->flags_01C |= 0x20000;
        }

        switch (state->state_00) {
        case 3:
            state->prior_state_10 = state->state_00;
            state->prior_index_14 = state->index_04;
            break;
        case 1:
        case 2:
        case 8:
            state->prior_state_10 = state->state_00;
            state->prior_value_16 = state->value_06;
            state->prior_index_14 = state->index_04;
            break;
        case 5:
            state->prior_state_10 = state->state_00;
            state->alt_value_1A = state->value_06;
            state->alt_index_1C = state->index_04;
            break;
        case 0:
        case 4:
        case 6:
            state->prior_state_10 = state->state_00;
            break;
        }
    }

    switch (battle_initiative) {
    case 0:
        lower = 4;
        upper = 11;
        break;
    case 2:
        lower = 0;
        upper = 3;
        break;
    default:
        lower = 0;
        upper = 11;
        break;
    }

    for (count = 0; count < 12; count++) {
        turn_order_candidates[count].index_00 = -1;
        turn_order_candidates[count].key_04 = -1;
        battle_turn_order[count] = -1;
    }

    count = 0;
    total = 0;
    for (i = lower; i <= upper; i++) {
        actor = battle_members[i];
        state = &battle_command_records[i];
        if (actor == 0 || (actor->flags_01C & 0x6500) != 0) {
            continue;
        }
        if (state->state_00 == 4) {
            actor->flags_01C |= 1;
        } else if (state->state_00 != -1) {
            turn_order_candidates[count].index_00 = i;
            count++;
            total += actor->weight_088;
            if (state->value_06 == 0x53) {
                linked = state->index_04;
                if (battle_command_records[linked].state_00 == 4) {
                    turn_order_candidates[count].index_00 = linked;
                    count++;
                    total += battle_members[linked]->weight_088;
                }
            }
        }
    }

    total /= count;
    list_states = battle_command_records;

    for (i = 0; i < count; i++) {
        candidate = &turn_order_candidates[i];
        index = candidate->index_00;

        if (candidate->key_04 == -1) {
            if (battle_command_goes_first_class(index) != 0) {
                switch (battle_piece_tasks[index]->payload_24->type_02) {
                case 0: candidate->key_04 = 0x40000; break;
                case 1: candidate->key_04 = 0x30000; break;
                case 2: candidate->key_04 = 0x60000; break;
                case 3: candidate->key_04 = 0x10000; break;
                case 4: candidate->key_04 = 0x50000; break;
                case 5: candidate->key_04 = 0x20000; break;
                default: candidate->key_04 = 0x10000; break;
                }
            } else {
                actor = battle_members[index];
                if (total / 2 != 0) {
                    candidate->key_04 = actor->weight_088 + (s32)game_rand() % (total / 2);
                } else {
                    candidate->key_04 = actor->weight_088;
                }
            }
        }

        if (list_states[index].value_06 == 0x53) {
            linked = list_states[index].index_04;
            row = &game_progress[battle_piece_tasks[linked]->payload_24->type_02];
            if ((row->flags_30 & 0xF0) != 0 || (row->flags_31 & 0xFF) != 0 ||
                (row->flags_32 & 3) != 0) {
                candidate->key_04 = 0x80000;
                for (j = 0; j < count; j++) {
                    if (turn_order_candidates[j].index_00 == linked) {
                        turn_order_candidates[j].key_04 = 0x70000;
                        switch (battle_command_records[linked].state_00) {
                        case 5:
                            value = battle_command_records[linked].value_06;
                            if (value != -1) {
                                item = &item_records[value - 0xF0];
                                if (item->enabled_14 != 0) {
                                    battle_id_table_add(value);
                                }
                            }
                            break;
                        case 1:
                            battle_members[linked]->counter_0FE++;
                            break;
                        }
                        battle_command_records[linked].state_00 = 2;
                        battle_command_records[linked].value_06 = 0x77;
                        break;
                    }
                }
            } else {
                list_states[index].value_06 = 0x54;
                if (battle_command_records[linked].state_00 == 4) {
                    for (j = 0; j < count; j++) {
                        if (turn_order_candidates[j].index_00 == linked) {
                            turn_order_candidates[j].index_00 = -1;
                            turn_order_candidates[j].key_04 = -1;
                            count--;
                            break;
                        }
                    }
                }
            }
        }
    }

    game_qsort(turn_order_candidates, count, sizeof(Candidate), sort_compare_second_word);
    for (i = 0; i < count; i++) {
        battle_turn_order[i] = turn_order_candidates[count - i - 1].index_00;
    }

    battle_turn_index = 0;
    current_battle_phase = 3;
    current_battle_phase_step = 0;
    for (i = 0; i <= 3; i++) {
        if (battle_members[i] != 0) {
            switch (battle_command_records[i].state_00) {
            case 5:
                value = battle_command_records[i].value_06;
                if (value != -1) {
                    item = &item_records[value - 0xF0];
                    if (item->enabled_14 != 0) {
                        battle_id_table_add(value);
                    }
                }
                break;
            case 1:
                battle_members[i]->counter_0FE++;
                break;
            }
        }
    }
}

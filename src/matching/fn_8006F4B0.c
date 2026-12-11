typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* One dropped item stack in the battle result (count, item id). */
typedef struct BattlePhaseVictoryResultsDrop {
    s16 count_00;
    s16 id_02;
} BattlePhaseVictoryResultsDrop;

/* Battle outcome block pointed to by party_spirit. */
typedef struct BattlePhaseVictoryResultsBattle {
    u8 pad_00;
    s8 level_01;
    u8 pad_02[0x0A];
    s16 value_0C;
    BattlePhaseVictoryResultsDrop drops_0E[8];
    u8 pad_2E[2];
    s32 exp_30;
    s32 gold_34;
    u8 copy_38[0x140];
} BattlePhaseVictoryResultsBattle;

/* Three-byte formation/gear record; entries 4..11 are checked. */
typedef struct BattlePhaseVictoryResultsGear {
    u8 pad_00[2];
    u8 id_02;
} BattlePhaseVictoryResultsGear;

typedef struct BattlePhaseVictoryResultsItem {
    s16 id_00;
    s8 count_02;
    u8 pad_03;
} BattlePhaseVictoryResultsItem;

typedef struct BattlePhaseVictoryResultsEntry {
    s8 slot_00;
    u8 active_01;
    u8 element_02;
    u8 level_03;
    s32 exp_04;
    s32 value_08;
    u8 stats_0C[6];
    u8 pad_12[2];
    s32 values_14[6];
    s16 deltas_2C[9];
    u8 flags_3E[5];
    u8 pad_43;
} BattlePhaseVictoryResultsEntry;

typedef struct BattlePhaseVictoryResultsResult {
    s32 share_00;
    s32 level_04;
    s32 gold_08;
    BattlePhaseVictoryResultsItem items_0C[3];
    s16 flags_18;
    u8 pad_1A[2];
    void *field_1C;
    BattlePhaseVictoryResultsEntry entries_20[4];
} BattlePhaseVictoryResultsResult;

typedef struct BattlePhaseVictoryResultsSlot {
    u8 pad_00[9];
    u8 field_09;
    u8 pad_0A[6];
} BattlePhaseVictoryResultsSlot;

/* Party member record, 0x5C bytes. */
typedef struct BattlePhaseVictoryResultsRecord {
    u8 pad_00[0x0B];
    u8 level_0B;
    u8 pad_0C[2];
    s8 value_0E;
    u8 pad_0F[0x0B];
    s16 value_1A;
    s16 value_1C;
    s16 value_1E;
    u8 pad_20[4];
    s32 exp_24;
    u8 pad_28[4];
    u8 flags_2C[5];
    u8 pad_31[3];
    u8 stats_34[6];
    s16 values_3A[5];
    s32 element_exp_44[6];
} BattlePhaseVictoryResultsRecord;

typedef struct BattlePhaseVictoryResultsParty {
    BattlePhaseVictoryResultsRecord records_00[8];
    u8 pad_2E0[0x48];
    s8 members_328[4];
    u8 pad_32C[0x18];
    s16 battles_344;
    s16 value_346;
    s16 milestones_348;
    u8 pad_34A[2];
    s32 gold_34C;
    s32 value_350;
    u8 pad_354[0x3C0];
    u8 copy_714[0x140];
} BattlePhaseVictoryResultsParty;

/* Per-member status block, 0x78 bytes. */
typedef struct BattlePhaseVictoryResultsStatus {
    u8 pad_00[0x18];
    s32 value_18;
    u8 pad_1C[0x44];
    s32 values_60[6];
} BattlePhaseVictoryResultsStatus;

typedef struct BattlePhaseVictoryResultsActor {
    u8 pad_00[0x100];
    s8 element_100;
} BattlePhaseVictoryResultsActor;

typedef struct BattlePhaseVictoryResultsDisplay {
    u8 pad_00[0xC8];
    u32 flags_C8;
} BattlePhaseVictoryResultsDisplay;

extern s32 current_battle_phase_step;
extern s16 battle_victory_timer;
extern BattlePhaseVictoryResultsSlot battle_slots[];
extern BattlePhaseVictoryResultsResult battle_result;
extern BattlePhaseVictoryResultsBattle *party_spirit;
extern BattlePhaseVictoryResultsGear *battle_formation;
extern BattlePhaseVictoryResultsParty game_progress;
extern BattlePhaseVictoryResultsStatus party_derived_stats[];
extern BattlePhaseVictoryResultsActor *battle_members[];
extern BattlePhaseVictoryResultsDisplay event_flag_bits;
extern s32 debug_battle_mode;
extern void *growth_tables;
extern s16 battle_setup[];
extern s16 battle_exit_route;
extern s32 battle_mode_state;

extern s32 battle_resources_ready(void);
extern s32 battle_slot_is_able(s8 index);
extern s32 battle_slot_readiness_filter(s32 index, s32 mode);
extern void battle_party_slot_load_record(s32 index);
extern void *arena_allocate_tracked(u32 size);
extern s32 party_member_set_experience(s32 member, s32 value);
extern void party_member_set_magic_experience(s32 member, s32 element, s32 value);
extern void arena_free_list0_clone(void *block);
extern void party_refresh_summary(void);
extern void *words_copy_block(u8 *destination, u8 *source, u32 size);
extern void inventory_add_item(s16 id);
extern u8 party_work_out_vyse_title(void);

static inline s32 fn_8006F4B0_all_special(BattlePhaseVictoryResultsGear *gear)
{
    s32 i;

    for (i = 4; i < 12; i++) {
        switch (gear[i].id_02) {
        case 0x1D:
        case 0x1E:
        case 0x29:
        case 0x3A:
        case 0x59:
        case 0x6D:
        case 0x79:
        case 0xFF:
            break;
        default:
            return 0;
        }
    }
    return 1;
}


void battle_phase_victory_results(void)
{
    s32 gold;
    s32 i;
    s16 id;
    s32 share;
    BattlePhaseVictoryResultsEntry *entry;
    BattlePhaseVictoryResultsEntry *old;
    BattlePhaseVictoryResultsEntry *prev;
    BattlePhaseVictoryResultsRecord *record;
    s32 j;
    s32 k;
    s32 count;
    s32 other;
    s8 element;
    s32 level;
    s32 amount;
    s32 slot;

    switch (current_battle_phase_step) {
    case 0:
        battle_victory_timer = 0x1C2;
        for (i = 0; i <= 3; i++) {
            if (battle_slot_is_able(i) != 0) {
                battle_slots[i].field_09 = 0;
            }
        }
        current_battle_phase_step = 1;
        break;
    case 1:
        if (battle_resources_ready() == 0) {
            return;
        }
        if (battle_victory_timer-- < 0) {
            current_battle_phase_step = 2;
        }
        for (i = 0; i <= 3; i++) {
            if (battle_slot_is_able(i) != 0 && battle_slot_readiness_filter(i, 0x16) == 0) {
                return;
            }
        }
        current_battle_phase_step = 2;
        break;
    case 2:
        count = 0;
        for (i = 0; i <= 3; i++) {
            battle_result.entries_20[i].slot_00 = -1;
            if (battle_slot_is_able(i) != 0) {
                count++;
            }
        }
        share = (party_spirit->exp_30 + count - 1) / count;
        battle_result.share_00 = share;
        battle_result.level_04 = party_spirit->level_01;
        gold = party_spirit->gold_34;
        battle_result.gold_08 = gold;
        game_progress.gold_34C += gold;
        if (game_progress.gold_34C > 99999999) {
            game_progress.gold_34C = 99999999;
        }
        battle_result.items_0C[0].id_00 = -1;
        battle_result.items_0C[0].count_02 = 0;
        battle_result.items_0C[1].id_00 = -1;
        battle_result.items_0C[1].count_02 = 0;
        battle_result.items_0C[2].id_00 = -1;
        battle_result.items_0C[2].count_02 = 0;
        for (i = 0; i < 8; i++) {
            id = party_spirit->drops_0E[i].id_02;
            if (id != -1) {
                for (k = 0; k < 3; k++) {
                    if (battle_result.items_0C[k].id_00 == id) {
                        battle_result.items_0C[k].count_02 += party_spirit->drops_0E[i].count_00;
                        k = 10;
                        break;
                    }
                }
                if (k != 10) {
                    for (k = 0; k < 3; k++) {
                        if (battle_result.items_0C[k].id_00 == -1) {
                            battle_result.items_0C[k].id_00 = id;
                            battle_result.items_0C[k].count_02 = party_spirit->drops_0E[i].count_00;
                            break;
                        }
                    }
                }
            }
        }
        battle_result.flags_18 = 0;
        if (fn_8006F4B0_all_special(battle_formation)) {
            battle_result.flags_18 |= 1;
        }
        battle_result.field_1C = growth_tables;
        old = arena_allocate_tracked(0x110);
        {
            BattlePhaseVictoryResultsStatus *status;

            for (i = 0; i <= 3; i++) {
                if (debug_battle_mode == 0 && (event_flag_bits.flags_C8 & 0x200) == 0) {
                    battle_party_slot_load_record(i);
                }
                gold = game_progress.members_328[i];
                if (gold == -1) {
                    break;
                }
                entry = &battle_result.entries_20[i];
                prev = &old[i];
                entry->slot_00 = gold;
                record = &game_progress.records_00[gold];
                entry->active_01 = 0;
                status = &party_derived_stats[gold];
                if (battle_slot_is_able(i) != 0) {
                    entry->active_01 = 1;
                }
                entry->element_02 = battle_members[i]->element_100;
                entry->level_03 = record->level_0B;
                entry->exp_04 = record->exp_24;
                entry->value_08 = status->value_18;
                for (k = 0; k < 6; k++) {
                    entry->stats_0C[k] = record->stats_34[k];
                    entry->values_14[k] = status->values_60[k];
                }
                for (k = 0; k < 5; k++) {
                    prev->flags_3E[k] = record->flags_2C[k];
                }
                prev->deltas_2C[0] = record->values_3A[0];
                prev->deltas_2C[1] = record->values_3A[1];
                prev->deltas_2C[2] = record->values_3A[2];
                prev->deltas_2C[3] = record->values_3A[3];
                prev->deltas_2C[4] = record->values_3A[4];
                prev->deltas_2C[5] = record->value_1A;
                prev->deltas_2C[8] = record->value_0E;
                prev->deltas_2C[7] = record->value_1E;
                prev->deltas_2C[6] = record->value_1C;
                if (battle_slot_is_able(i) != 0) {
                    party_member_set_experience(gold, record->exp_24 + share);
                }
                entry->deltas_2C[0] = record->values_3A[0] - prev->deltas_2C[0];
                entry->deltas_2C[1] = record->values_3A[1] - prev->deltas_2C[1];
                entry->deltas_2C[2] = record->values_3A[2] - prev->deltas_2C[2];
                entry->deltas_2C[3] = record->values_3A[3] - prev->deltas_2C[3];
                entry->deltas_2C[4] = record->values_3A[4] - prev->deltas_2C[4];
                entry->deltas_2C[5] = record->value_1A - prev->deltas_2C[5];
                entry->deltas_2C[8] = record->value_0E - prev->deltas_2C[8];
                entry->deltas_2C[7] = record->value_1E - prev->deltas_2C[7];
                entry->deltas_2C[6] = record->value_1C - prev->deltas_2C[6];
            }
        }
        for (i = 0; i <= 3; i++) {
            slot = game_progress.members_328[i];
            if (slot == -1) {
                break;
            }
            if (battle_slot_is_able(i) != 0) {
                element = battle_members[i]->element_100;
                for (j = 0; j <= 3; j++) {
                    if (battle_slot_is_able(j) != 0) {
                        other = game_progress.members_328[j];
                        if (other == -1) {
                            break;
                        }
                        level = party_spirit->level_01;
                        amount = level + game_progress.records_00[other].element_exp_44[element];
                        if (slot == other) {
                            amount += level;
                        }
                        party_member_set_magic_experience(other, element, amount);
                    }
                }
            }
        }
        for (i = 0; i <= 3; i++) {
            if (battle_slot_is_able(i) != 0) {
                slot = game_progress.members_328[i];
                if (slot == -1) {
                    break;
                }
                record = &game_progress.records_00[slot];
                prev = &old[i];
                entry = &battle_result.entries_20[i];
                for (k = 0; k < 5; k++) {
                    entry->flags_3E[k] = record->flags_2C[k] & ~prev->flags_3E[k];
                }
            }
        }
        arena_free_list0_clone(old);
        party_refresh_summary();
        words_copy_block(game_progress.copy_714, party_spirit->copy_38, 0x140);
        game_progress.value_350 = party_spirit->value_0C;
        for (i = 0; i < 3; i++) {
            id = battle_result.items_0C[i].id_00;
            if (id != -1) {
                for (count = 0; count < battle_result.items_0C[i].count_02; count++) {
                    inventory_add_item(id);
                }
            }
        }
        switch (battle_setup[0]) {
        case 0x1F:
        case 0x32:
        case 0x35:
            battle_exit_route = 4;
            break;
        default:
            battle_exit_route = 0;
            break;
        }
        battle_mode_state = 6;
        if (++game_progress.battles_344 > 30000) {
            game_progress.battles_344 = 30000;
        }
        if (game_progress.battles_344 % 10 == 0) {
            if (++game_progress.milestones_348 > 0xFF) {
                game_progress.milestones_348 = 0xFF;
            }
            party_work_out_vyse_title();
        }
        break;
    }
}

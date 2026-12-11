typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattlePhaseSideRanActor {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0xE0];
    u8 level_100;
} BattlePhaseSideRanActor;

typedef struct BattlePhaseSideRanMember {
    s8 index_00;
    u8 alive_01;
    u8 level_02;
    u8 kind_03;
    u32 stats_04;
    u32 resource_08;
    u8 values_0C[6];
    u8 pad_12[2];
    u32 items_14[6];
    s16 deltas_2C[9];
    u8 flags_3E[5];
    u8 pad_43;
} BattlePhaseSideRanMember;

typedef struct BattlePhaseSideRanParty {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s16 field_0C;
    u8 field_0E;
    u8 pad_0F;
    s16 field_10;
    u8 field_12;
    u8 pad_13;
    s16 field_14;
    u8 field_16;
    u8 pad_17;
    s16 mode_18;
    u8 pad_1A[2];
    s32 field_1C;
    BattlePhaseSideRanMember members_20[4];
} BattlePhaseSideRanParty;

typedef struct BattlePhaseSideRanRecord {
    u8 pad_00[0x0B];
    u8 kind_0B;
    u8 pad_0C[0x18];
    u32 stats_24;
    u8 pad_28[0x0C];
    u8 values_34[6];
    u8 pad_3A[0x22];
} BattlePhaseSideRanRecord;

typedef struct BattlePhaseSideRanStore {
    u8 pad_00[0x18];
    u32 resource_18;
    u8 pad_1C[0x44];
    u32 items_60[6];
} BattlePhaseSideRanStore;

typedef struct BattlePhaseSideRanBattle {
    BattlePhaseSideRanRecord records_00[8];
    u8 pad_2E0[0x48];
    s8 members_328[4];
    u8 pad_32C[0x1A];
    s16 counter_346;
    s16 timer_348;
    u8 pad_34A[6];
    s32 value_350;
    u8 pad_354[0x3C0];
    u8 copy_714[0x140];
} BattlePhaseSideRanBattle;

typedef struct BattlePhaseSideRanEntry {
    u8 pad_00[2];
    u8 id_02;
} BattlePhaseSideRanEntry;


typedef struct BattlePhaseSideRanSave {
    u8 pad_00[0x0C];
    s16 value_0C;
    u8 pad_0E[0x2A];
    u8 copy_38[0x140];
} BattlePhaseSideRanSave;

typedef struct BattlePhaseSideRanDisplay {
    u8 pad_00[0xC8];
    u32 flags_C8;
} BattlePhaseSideRanDisplay;

extern BattlePhaseSideRanActor *battle_members[4];
extern BattlePhaseSideRanParty battle_result;
extern BattlePhaseSideRanBattle game_progress;
extern BattlePhaseSideRanStore party_derived_stats[];
extern BattlePhaseSideRanDisplay event_flag_bits;
extern BattlePhaseSideRanEntry *battle_formation;
extern BattlePhaseSideRanSave *party_spirit;
extern s32 debug_battle_mode;
extern s32 growth_tables;
extern s16 battle_exit_route;
extern s32 battle_mode_state;

extern void battle_party_slot_load_record(s32 index);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void party_work_out_vyse_title(void);
extern void party_refresh_summary(void);

/* Entries 4..11 of the three-byte gear/formation table must all be special ids. */
static inline s32 formation_is_valid(BattlePhaseSideRanEntry *entry)
{
    s32 i;

    for (i = 4; i < 12; i++) {
        switch (entry[i].id_02) {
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

void battle_phase_side_ran(void)
{
    s32 i;
    s32 index;
    BattlePhaseSideRanMember *member;
    BattlePhaseSideRanRecord *record;
    BattlePhaseSideRanStore *store;
    BattlePhaseSideRanActor *actor;
    s32 k;

    index = 0;
    for (i = 0; i < 4; i++) {
        battle_result.members_20[i].index_00 = -1;
        if (battle_members[i] != 0 && (battle_members[i]->flags_1C & 0x100)) {
            index++;
        }
    }
    battle_result.field_00 = 0;
    battle_result.field_04 = 0;
    battle_result.field_08 = 0;
    battle_result.field_0C = -1;
    battle_result.field_0E = 0;
    battle_result.field_10 = -1;
    battle_result.field_12 = 0;
    battle_result.field_14 = -1;
    battle_result.field_16 = 0;
    battle_result.mode_18 = 0;
    if (formation_is_valid(battle_formation)) {
        battle_result.mode_18 |= 2;
    }
    battle_result.field_1C = growth_tables;
    for (i = 0; i <= 3; i++) {
        if (debug_battle_mode == 0 && (event_flag_bits.flags_C8 & 0x200) == 0) {
            battle_party_slot_load_record(i);
        }
        index = game_progress.members_328[i];
        if (index == -1) {
            break;
        }
        member = &battle_result.members_20[i];
        actor = battle_members[i];
        record = &game_progress.records_00[index];
        store = &party_derived_stats[index];
        member->index_00 = index;
        member->alive_01 = 0;
        if (actor != 0 && (actor->flags_1C & 0x100) == 0) {
            member->alive_01 = 1;
        }
        actor = battle_members[i];
        member->level_02 = actor->level_100;
        member->kind_03 = record->kind_0B;
        member->stats_04 = record->stats_24;
        member->resource_08 = store->resource_18;
        member->kind_03 = record->kind_0B;
        for (k = 0; k < 6; k++) {
            member->values_0C[k] = record->values_34[k];
            member->items_14[k] = store->items_60[k];
        }
        member->deltas_2C[0] = 0;
        member->deltas_2C[1] = 0;
        member->deltas_2C[2] = 0;
        member->deltas_2C[3] = 0;
        member->deltas_2C[4] = 0;
        member->deltas_2C[5] = 0;
        member->deltas_2C[8] = 0;
        member->deltas_2C[7] = 0;
        member->deltas_2C[6] = 0;
        for (k = 0; k < 5; k++) {
            member->flags_3E[k] = 0;
        }
    }
    words_copy_block(game_progress.copy_714, party_spirit->copy_38, 0x140);
    game_progress.value_350 = party_spirit->value_0C;
    if (++game_progress.counter_346 > 30000) {
        game_progress.counter_346 = 30000;
    }
    if (game_progress.counter_346 % 3 == 0) {
        game_progress.timer_348--;
        if (game_progress.timer_348 < 0) {
            game_progress.timer_348 = 0;
        }
        party_work_out_vyse_title();
    }
    party_refresh_summary();
    battle_exit_route = 0;
    battle_mode_state = 6;
}

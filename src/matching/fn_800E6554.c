typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsDrawMemberRowsMember {
    u8 pad_00[4];
    u16 param_04;
    u16 param_06;
    u16 param_08;
    u16 param_0A;
    u16 param_0C;
    u16 param_0E;
    u16 param_10;
    u16 param_12;
    u16 param_14;
    u8 pad_16[4];
    s8 pair_1A[2];
    s8 pair_1C[2];
    s8 queue_1E[0x24];
} BattleResultsDrawMemberRowsMember;

typedef struct BattleResultsDrawMemberRowsEntry {
    s16 side_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 index_08[2];
    f32 value_0C[2];
} BattleResultsDrawMemberRowsEntry;

typedef struct BattleResultsDrawMemberRowsRecord {
    u8 pad_00[4];
    s32 total_04;
    s32 next_08;
} BattleResultsDrawMemberRowsRecord;

typedef struct BattleResultsDrawMemberRowsState {
    u8 pad_00[0x0C];
    s32 count_0C;
    u8 pad_10[0x40];
    BattleResultsDrawMemberRowsRecord records_50[4];
    u8 targets_80[4][0x38];
    u8 pad_160[0x60];
    BattleResultsDrawMemberRowsMember members_1C0[4];
    BattleResultsDrawMemberRowsEntry entries_2C8[4];
} BattleResultsDrawMemberRowsState;

extern BattleResultsDrawMemberRowsState *battle_results_state;

/* Defined with an s16 row; this call site passes the member index unnarrowed. */
extern void battle_results_draw_experience_row(s32 row, s32 total, s32 next, s16 slot, f32 scale);
extern void battle_results_draw_stat_row(f32 value, s32 kind, s32 index, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 target);
extern void battle_results_draw_bonus_row(f32 value, s32 index, void *target, s32 slot);
extern void battle_results_draw_item_row(f32 value, s32 index, s32 first, s32 second, s32 slot);

static inline void update_entry(f32 value, s32 i, s32 kind, s32 index, BattleResultsDrawMemberRowsMember *member)
{
    s32 whole;

    whole = (s32)value;
    switch (kind) {
    case 1:
        battle_results_draw_experience_row(i, battle_results_state->records_50[i].total_04, battle_results_state->records_50[i].next_08, index, value);
        break;
    case 2:
        battle_results_draw_stat_row((f32)(s16)whole, 2, i, member->param_04, member->param_06, member->param_08,
                    member->param_14, index);
        break;
    case 3:
        battle_results_draw_stat_row((f32)(s16)whole, 3, i, member->param_0A, member->param_0C, member->param_0E,
                    -1, index);
        break;
    case 4:
        battle_results_draw_stat_row((f32)(s16)whole, 4, i, member->param_10, -1, member->param_12, -1, index);
        break;
    case 5:
        battle_results_draw_bonus_row((f32)(s16)whole, i, battle_results_state->targets_80[i], index);
        break;
    case 6:
        battle_results_draw_item_row((f32)(s16)whole, i, member->pair_1A[0], member->pair_1A[1], index);
        break;
    case 7:
        battle_results_draw_item_row((f32)(s16)whole, i, member->pair_1C[0], member->pair_1C[1], index);
        break;
    }
}

void battle_results_draw_member_rows(void)
{
    s32 k;
    s32 i;
    BattleResultsDrawMemberRowsEntry *entry;
    BattleResultsDrawMemberRowsMember *member;

    for (i = 0; (s16)i < battle_results_state->count_0C; i++) {
        entry = &battle_results_state->entries_2C8[i];
        member = &battle_results_state->members_1C0[i];
        for (k = 0; (s16)k < 2; k++) {
            update_entry(entry->value_0C[k], i, entry->kind_04[k], entry->index_08[k], member);
        }
    }
}

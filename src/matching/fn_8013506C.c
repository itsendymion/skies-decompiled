typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipSummarySnapshotCell {
    s16 value_00;
    u8 flag_02;
    u8 pad_03;
} ShipSummarySnapshotCell;

typedef struct ShipSummarySnapshotSummary {
    s8 head_00[4];
    s16 level_04;
    s16 hp_06;
    s16 mp_08;
    s16 zero_0A;
    s16 mpMax_0C;
    ShipSummarySnapshotCell grid_0E[10][8];
    ShipSummarySnapshotCell extra_14E[5][6];
} ShipSummarySnapshotSummary;

typedef struct ShipSummarySnapshotState {
    u8 head_00[4];
    u8 pad_04[0x1C];
    s16 level_20;
    u8 pad_22[0x3EC - 0x22];
    ShipSummarySnapshotCell grid_3EC[10][8];
    u8 pad_52C[0x66C - 0x52C];
    ShipSummarySnapshotCell extra_66C[5][6];
} ShipSummarySnapshotState;

typedef struct ShipSummarySnapshotGame {
    u8 pad_00[0x328];
    ShipSummarySnapshotState state_328;
    u8 pad_A0C[0x1568 - 0x328 - sizeof(ShipSummarySnapshotState)];
    s8 party_1568[0x138];
} ShipSummarySnapshotGame;

typedef struct ShipSummarySnapshotConfig {
    u8 pad_00[0x2D0];
    s16 hpBase_2D0;
    s16 mpBase_2D2;
} ShipSummarySnapshotConfig;

extern ShipSummarySnapshotGame game_progress;
extern ShipSummarySnapshotConfig party_derived_stats;

extern void ship_stats_active_selectors(void *selectors);
extern s32 ship_stats_value_18_capped_99(s8 *party, void *selectors);
extern s32 ship_stats_value_1a_capped_99(s8 *party, void *selectors);

void ship_summary_snapshot(ShipSummarySnapshotSummary *summary)
{
    s8 selectors[0x18];
    s8 *party;
    ShipSummarySnapshotState *state;
    s32 value;
    u32 i;
    s32 j;

    if (summary == 0) {
        return;
    }
    party = (s8 *)&game_progress + 0x1568;
    state = &game_progress.state_328;
    if (game_progress.party_1568[0] < 0) {
        party = 0;
    }
    ship_stats_active_selectors(selectors);
    summary->head_00[0] = state->head_00[0];
    summary->head_00[1] = state->head_00[1];
    summary->head_00[2] = state->head_00[2];
    summary->head_00[3] = state->head_00[3];
    summary->level_04 = game_progress.state_328.level_20;
    summary->hp_06 = party_derived_stats.hpBase_2D0;
    summary->hp_06 += ship_stats_value_18_capped_99(party, selectors);
    if (summary->hp_06 >= 0x63) {
        value = 0x63;
    } else {
        value = summary->hp_06;
    }
    summary->hp_06 = value;
    summary->mp_08 = party_derived_stats.mpBase_2D2;
    summary->mp_08 += ship_stats_value_1a_capped_99(party, selectors);
    summary->mpMax_0C = summary->mp_08;
    summary->zero_0A = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++) {
            summary->grid_0E[i][j].value_00 = state->grid_3EC[i][j].value_00;
            summary->grid_0E[i][j].flag_02 = state->grid_3EC[i][j].flag_02;
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            summary->extra_14E[i][j].value_00 = state->extra_66C[i][j].value_00;
            summary->extra_14E[i][j].flag_02 = state->extra_66C[i][j].flag_02;
        }
    }
}

typedef signed int s32;
typedef unsigned char u8;

extern u8 shared_party_record[];
extern u8 game_progress[];

extern void ship_summary_snapshot(void *state);
extern void ship_summary_member_copy(void *record, s32 index, s32 value);
extern void ship_party_ship_init_from_config(void *state);
extern void ship_stats_active_selectors(void *local);
extern s32 ship_stats_reserved_zero(void *config, void *local);

typedef struct ShipSummaryRefreshRecordsSelection {
    s32 value;
    void *config;
} ShipSummaryRefreshRecordsSelection;

void ship_summary_refresh_records(void)
{
    ShipSummaryRefreshRecordsSelection selection;
    s32 index;
    u8 *records;
    u8 *state;
    u8 local[0x14];

    state = shared_party_record;
    ship_summary_snapshot(state);
    selection.value = 0;
    if (state + 0x1C6 != 0) {
        selection.config = game_progress + 0x1568;
        if (*(signed char *)selection.config < 0) {
            selection.config = (void *)selection.value;
        }
        if (selection.config != 0) {
            ship_stats_active_selectors(local);
            selection.value = ship_stats_reserved_zero(selection.config, local);
        }
        index = 0;
        records = state + 0x1C6;
        for (; index < 4; index++, records += 0x1C) {
            ship_summary_member_copy(records, index, selection.value);
        }
    }
    ship_party_ship_init_from_config(state + 0x238);
}

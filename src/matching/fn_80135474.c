typedef signed int s32;
typedef unsigned char u8;

extern u8 shared_party_record[];
extern u8 game_progress[];

extern void ship_summary_snapshot(void *state);
extern void ship_summary_member_copy(void *record, s32 index, s32 value);
extern void ship_party_ship_init_from_config(void *state);
extern void ship_stats_active_selectors(void *local);
extern s32 ship_stats_reserved_zero(void *config, void *local);


extern u8 ship_side_record_table[];
extern void ship_record_init_from_template(void *record, int value);
static inline void reset_and_set_records(int count, int *values)
{
    s32 index;
    u8 *record;
    int *cursor;
    u8 *records;
    u8 *state;
    u8 local[0x14];
    void *config;
    s32 value;
    int slot;

    state = shared_party_record;
    ship_summary_snapshot(state);
    value = 0;
    records = state + 0x1C6;
    if (records != 0) {
        config = game_progress + 0x1568;
        if (*(signed char *)config < 0) {
            config = (void *)value;
        }
        if (config != 0) {
            ship_stats_active_selectors(local);
            value = ship_stats_reserved_zero(config, local);
        }
        index = 0;
        for (; index < 4; index++, records += 0x1C) {
            ship_summary_member_copy(records, index, value);
        }
    }
    ship_party_ship_init_from_config(state + 0x238);
    record = ship_side_record_table;
    if (record == 0 || values == 0 || count <= 0 || count > 4) return;
    cursor = values;
    for (slot = 0; slot < count; slot++) {
        ship_record_init_from_template(record, *cursor);
        cursor++;
        record += 0x10C;
    }
}
void ship_summary_refresh_with_values(int count, int *values)
{
    if (values == 0 || count > 4) return;
    reset_and_set_records(count, values);
}

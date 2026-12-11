typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipStatsOptionValueEntry {
    u8 pad_00[0x12];
    s8 kind_12;
    u8 pad_13;
    s16 value_14;
    u8 pad_16[0x0E];
} ShipStatsOptionValueEntry;

extern ShipStatsOptionValueEntry crew_records[];

static inline s32 index_ok(s32 index)
{
    s32 result = 0;

    if (index >= 0 && index < 0x16) {
        result = 1;
    }
    return result;
}

static inline s32 kind_ok(s32 kind)
{
    s32 result = 0;

    if (kind >= 0 && kind < 0x62) {
        result = 1;
    }
    return result;
}

static inline s32 entry_value_for_kind(s32 index, s32 kind)
{
    s32 result = 0;
    s32 value;

    if (&crew_records[index].kind_12 != 0) {
        if (kind_ok(kind) != 0) {
            value = crew_records[index].kind_12;
            if (value == kind) {
                result = crew_records[index].value_14;
            }
        }
    }
    return result;
}

s32 ship_stats_option_value(s32 index, s32 kind)
{
    s32 result;

    result = 0;
    if (index_ok(index) != 0) {
        if (kind_ok(kind) != 0) {
            result = entry_value_for_kind(index, kind);
        }
    }
    return result;
}

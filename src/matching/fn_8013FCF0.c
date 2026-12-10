typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s8 ship_command_window[];

extern u8 *ship_party_record(void);

static inline s32 fn_8013FCF0_level(s32 slot)
{
    s32 found;
    s32 level;
    s8 *stats;

    stats = (s8 *)(ship_party_record() + 0x238);
    level = 4;
    found = 0;
    if (stats != 0 && slot >= 0 && slot < 5 && stats[slot * 0x22 + 0x74] >= 0) {
        found = 1;
    }
    if (found != 0) {
        level = stats[slot * 0x22 + 0x74];
    }
    return level;
}

s32 ship_command_row_level_rules(s32 target, s32 row, s32 count)
{
    s32 limit;
    s8 *record;
    s32 result = 0;
    s32 i;

    limit = target;
    if (target > count) {
        limit = count;
    }
    i = -count;
    record = ship_command_window + i * 5;
    for (; i < limit; record += 5, i++) {
        if (record[0x14] == 4 && row == record[0x15]) {
            s32 slot;
            s32 level;
            s32 value;

            slot = record[0x16];
            level = fn_8013FCF0_level(slot);
            value = record[0x18];
            switch (level) {
            case 1:
                if (target <= value) {
                    result |= 4;
                }
                break;
            case 2:
                if (target == value) {
                    result |= 8;
                }
                break;
            }
        }
    }
    return result;
}

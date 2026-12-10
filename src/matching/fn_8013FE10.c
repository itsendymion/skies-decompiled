typedef signed char s8;
typedef signed int s32;

extern s8 *ship_party_record(void);
extern s32 ship_command_row_level_rules(s32 index, s32 mode, s32 count);
extern s8 ship_command_window[];

s32 ship_command_cell_flags(s32 index, s32 mode)
{
    s32 count = 0;
    s32 result = 0;
    s8 *table;

    table = ship_party_record();
    if (table != 0) {
        count = 0;
        if (table[0] >= 0) {
            count = 1;
            if (table[1] >= 0) {
                count = 2;
                if (table[2] >= 0) {
                    count = 3;
                    if (table[3] >= 0) {
                        count = 4;
                    }
                }
            }
        }
    }

    if (index >= 0 && index < count &&
        ship_command_window[index * 5 + 0x14] != -1 &&
        ship_command_window[index * 5 + 0x15] == mode) {
        result = 1;
    } else {
        if (index >= 0 && index < count) {
            if (ship_command_window[index * 5 + 0x14] != -1) {
                result = 2;
                goto call_flags;
            }
        }

        if (index < count) {
            goto call_flags;
        }
        result = 0x10;

call_flags:
        {
            result |= ship_command_row_level_rules(index, mode, count);
        }
    }
    return result;
}

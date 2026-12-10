typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s8 ship_command_window[];

extern u8 *ship_party_record(void);
extern s32 ship_command_bound_selection(s32 slot, s32 start, s32 value, s32 adjustment, s32 budget);
extern void ship_choice_grid_set_slot(s8 row, s8 column, u8 value);

static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = (s8 *)ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

static inline s32 member_level(s32 slot)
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

void ship_command_clamp_target_range(s32 slot, s32 start, s32 column, s32 budget)
{
    s32 end;
    s32 allowance;
    s8 *record;
    s32 count;
    s32 result;
    s32 limit;
    s32 sum;
    s32 last;

    count = party_count();
    end = count * 2 - 1;
    switch (member_level(slot)) {
    case 1:
        end = ship_command_bound_selection(slot, start, end, 0, budget);
        break;
    case 2: {
        s8 *stats;
        s32 found;

        stats = (s8 *)(ship_party_record() + 0x238);
        allowance = -1;
        found = 0;
        if (stats != 0 && slot >= 0 && slot < 5 && stats[slot * 0x22 + 0x74] >= 0) {
            found = 1;
        }
        if (found != 0) {
            allowance = stats[slot * 0x22 + 0x7E];
        }
        count = party_count();
        limit = count * 2;
        if (start + 1 < 0 || allowance - 1 < 0 || limit <= 0) {
            result = end;
        } else {
            result = limit - 1;
            if (allowance + start < result) {
                result = allowance + start;
            }
            sum = end > 0 ? end : 0;
            if (sum < result) {
                result = sum;
            }
            if (result < start + 1 || result >= limit) {
                result = end;
            }
        }
        end = result;
        break;
    }
    }

    count = party_count();
    last = end;
    if (end > count - 1) {
        last = count - 1;
    }
    start++;
    record = ship_command_window + start * 5;
    for (; start <= last; record += 5, start++) {
        if (record[0x14] != -1 && column != record[0x15]) {
            ship_choice_grid_set_slot((s8)start, (s8)column, 0x11);
        }
    }
    for (; start <= end; start++) {
        ship_choice_grid_set_slot((s8)start, (s8)column, 0x11);
    }
}

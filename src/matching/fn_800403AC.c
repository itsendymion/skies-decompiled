typedef signed short s16;
typedef signed int s32;

typedef struct Fn800403ACEntry {
    s16 value;
    s16 duration;
} Fn800403ACEntry;

static inline s16 find_loop_entry(Fn800403ACEntry *table, s16 first, s16 last, s16 loop_tick)
{
    s16 duration;
    s16 sum;
    Fn800403ACEntry *entry;

    sum = 0;
    entry = &table[first];
    while ((duration = entry->duration) != 0 && first <= last) {
        sum += duration;
        if (sum > loop_tick) {
            return table[first].value;
        }
        entry++;
        first++;
    }
    return -1;
}

s16 battle_effect_keyframe_value(s16 tick, Fn800403ACEntry *table, s16 first, s16 last)
{
    Fn800403ACEntry *entry;
    s16 duration;
    s16 i;
    s16 total;
    s16 loop_duration;

    if (table[0].duration == 0 || (table[1].duration == 0 && table[0].duration == 1 && table[0].value == 0)) {
        return -1;
    }
    entry = table;
    i = 0;
    total = 0;
    loop_duration = 0;
    while ((duration = entry->duration) != 0 && i < 64) {
        total += duration;
        if (total > tick) {
            return table[i].value;
        }
        if (i >= first && i <= last) {
            loop_duration += duration;
        }
        entry++;
        i++;
    }
    if (first >= last) {
        return table[i - 1].value;
    }
    tick -= total;
    tick %= loop_duration;
    return find_loop_entry(table, first, last, tick);
}

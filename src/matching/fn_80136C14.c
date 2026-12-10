typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Spell {
    u8 pad_00[0x16];
    s8 enabled_16;
    s8 cost_17;
    u8 pad_18[0x0C];
} Spell;

extern s8 ship_command_window[];
extern Spell crew_records[];

extern u8 *ship_party_record(void);

static inline s32 list_spell(s8 *list, s32 index)
{
    s32 result = 22;
    s32 valid = index >= 0 && index < 6;

    if (valid) {
        result = list[index];
    }
    return result;
}

static inline s32 valid_spell(s32 id)
{
    return id >= 0 && id < 22;
}

static inline s32 spell_learned(s32 id)
{
    s32 learned = 0;
    u8 *stats = ship_party_record() + 0x238;

    if (stats != 0 && valid_spell(id)) {
        learned = *(u32 *)(stats + 0x58) & (1 << id);
        learned = learned != 0;
    }
    return learned;
}

static inline s32 spell_enabled(Spell *spell)
{
    s32 enabled = 0;

    if (spell != 0 && spell->enabled_16 >= 0) {
        enabled = 1;
    }
    return enabled;
}

static inline s32 spell_cost(Spell *spell)
{
    s32 cost = 100;

    if (spell != 0) {
        cost = spell->cost_17;
    }
    return cost;
}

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

static inline s32 find_caster(s32 first, s32 last, s32 id)
{
    s32 result = -1;

    if (first >= -4 && last < 4) {
        for (result = first; result <= last; result++) {
            if (ship_command_window[0x14 + result * 5] == 7 &&
                id == ship_command_window[0x16 + result * 5]) {
                break;
            }
        }
    }
    return result;
}

static inline s32 spell_queued(s32 id)
{
    s32 queued = 1;
    s32 count = party_count();
    s32 index = -1;

    if (count > 0 && count <= 4) {
        index = find_caster(0, count - 1, id);
    }
    if (index >= 0 && index == count) {
        queued = 0;
    }
    return queued;
}

static inline s32 spell_usable(s8 *list, s32 index)
{
    s32 usable = 0;
    s32 id = list_spell(list, index);

    if (valid_spell(id)) {
        if (spell_learned(id)) {
            usable = 1;
        }
    }
    return usable;
}

static inline s32 spell_available(s8 *list, s32 index)
{
    s32 enabled = 0;
    Spell *table = crew_records;
    s32 id = list_spell(list, index);

    if (valid_spell(id)) {
        if (spell_enabled(table + id)) {
            enabled = 1;
        }
    }
    return enabled;
}

static inline s32 spell_blocked(s32 id)
{
    s32 blocked = 1;
    u8 *stats = ship_party_record() + 0x238;

    if (stats != 0) {
        if (valid_spell(id)) {
            if (spell_learned(id)) {
                if ((*(u32 *)(stats + 0x5C) & (1 << id)) == 0) {
                    if (!spell_queued(id)) {
                        blocked = 0;
                    }
                }
            }
        }
    }
    return blocked;
}

static inline s32 list_blocked(s8 *list, s32 index)
{
    s32 blocked = 1;
    s32 id = list_spell(list, index);

    if (valid_spell(id)) {
        if (!spell_blocked(id)) {
            blocked = 0;
        }
    }
    return blocked;
}

static inline s32 list_cost(s8 *list, s32 index)
{
    Spell *table = crew_records;
    s32 cost = 100;
    s32 id = list_spell(list, index);

    if (valid_spell(id)) {
        cost = spell_cost(table + id);
    }
    return cost;
}

s32 ship_option_can_choose(s8 *list, s32 index, s32 budget)
{
    s32 result = 0;

    if (list != 0) {
        if (spell_usable(list, index)) {
            if (spell_available(list, index)) {
                if (!list_blocked(list, index)) {
                    if (budget >= list_cost(list, index)) {
                        result = 1;
                    }
                }
            }
        }
    }
    return result;
}

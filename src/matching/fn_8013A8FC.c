typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipMenuFillMemberListsMember {
    u8 pad_00[0x14];
    s8 kind_14;
    u8 pad_15[0x0A];
    s8 level_1F;
    s8 bonus_20;
    u8 pad_21;
} ShipMenuFillMemberListsMember;

typedef struct ShipMenuFillMemberListsRoster {
    u8 pad_00[0x11];
    s8 rank_11;
    u8 pad_12[0x4E];
    ShipMenuFillMemberListsMember members_60[5];
} ShipMenuFillMemberListsRoster;

typedef struct ShipMenuFillMemberListsParty {
    s8 order_000[4];
    u8 pad_004[0x234];
    ShipMenuFillMemberListsRoster roster_238;
} ShipMenuFillMemberListsParty;

typedef struct ShipMenuFillMemberListsRecord {
    s16 state_00;
    u8 pad_02[2];
} ShipMenuFillMemberListsRecord;

extern s8 ship_command_window[];

extern ShipMenuFillMemberListsParty *ship_party_record(void);
extern ShipMenuFillMemberListsRecord *ship_weighted_record_slot_base(void);
extern void ship_battle_list_copy_row_entries(ShipMenuFillMemberListsMember **entries);
extern void ship_battle_list_copy_row_values(s8 *values);
extern void ship_battle_list_copy_row_icons(s8 *types);
extern void ship_battle_list_set_row_mask(s32 mask);

static inline s32 party_count(void)
{
    s32 count = 0;
    ShipMenuFillMemberListsParty *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party->order_000[count] < 0) {
                break;
            }
        }
    }
    return count;
}

static inline s32 member_selected(s32 index)
{
    s32 selected = 0;
    s32 count = party_count();
    if (index >= 0 && index < count && ship_weighted_record_slot_base()[index].state_00 == 2) {
        selected = 1;
    }
    return selected;
}

static inline s32 any_selected(void)
{
    s32 count = party_count();
    s32 found = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        if (member_selected(i)) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline void initialize(ShipMenuFillMemberListsMember **entries, s8 *values, s8 *types, s8 *flags)
{
    s32 i;
    if (entries == 0) {
        return;
    }
    if (values == 0) {
        return;
    }
    if (types == 0) {
        return;
    }
    if (flags == 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        entries[i] = 0;
        values[i] = -1;
        types[i] = -1;
        flags[i] = 0;
    }
}

static inline s32 member_valid(ShipMenuFillMemberListsRoster *roster, s32 index)
{
    s32 valid = 0;
    if (roster != 0 && index >= 0 && index < 5 && roster->members_60[index].kind_14 >= 0) {
        valid = 1;
    }
    return valid;
}

static inline s32 member_kind(ShipMenuFillMemberListsRoster *roster, s32 index)
{
    s32 kind = 4;
    if (member_valid(roster, index)) {
        kind = roster->members_60[index].kind_14;
    }
    return kind;
}

static inline s32 get_value(ShipMenuFillMemberListsMember *member)
{
    s32 value = 100;
    if (member) {
        value = member->level_1F + member->bonus_20;
    }
    return value;
}

static inline s32 rank_ready(void)
{
    s32 ready = 0;
    ShipMenuFillMemberListsRoster *roster = &ship_party_record()->roster_238;
    if (roster != 0 && roster->rank_11 >= 2) {
        ready = 1;
    }
    return ready;
}

static inline s32 find_member(s32 first, s32 last, s32 member) {
    s32 result = -1;
    if (first >= -4 && last < 4) {
        for (result = first; result <= last; result++) {
            if (ship_command_window[0x14 + result * 5] == 4 &&
                member == ship_command_window[0x16 + result * 5]) break;
        }
    }
    return result;
}
static inline s32 already_used(s32 member) {
    s32 used = 1;
    s32 count = party_count();
    s32 index = -1;
    if (count > 0 && count <= 4) index = find_member(0, count - 1, member);
    if (index >= 0 && index == count) used = 0;
    return used;
}

static inline s32 get_mask(s8 *flags)
{
    s32 mask = 0;
    s32 i;
    if (flags != 0) {
        for (i = 3; i >= 0; i--) {
            mask <<= 1;
            mask |= flags[i];
        }
    }
    return mask;
}

/* Fills the battle menu's member lists: for each of the first four valid roster members, its entry, value
 * (level + bonus), icon type by member kind (kind 3 depends on the roster rank) and whether it is selectable
 * (value within `limit`, not already used this turn, and for kind 3 only while a party slot is in state 2). */
void ship_menu_fill_member_lists(s32 limit)
{
    s32 i;
    s8 values[6];
    s8 types[6];
    s8 flags[6];
    ShipMenuFillMemberListsMember *members;
    ShipMenuFillMemberListsMember *member;
    s32 found;
    ShipMenuFillMemberListsMember *entries[6];
    ShipMenuFillMemberListsRoster *roster;
    ShipMenuFillMemberListsParty *party;
    s32 mask;
    s32 type;

    party = ship_party_record();
    roster = &party->roster_238;
    members = party->roster_238.members_60;
    found = any_selected();

    initialize(entries, values, types, flags);
    for (i = 0; i < 4; i++) {
        if (member_valid(roster, i)) {
            member = &members[i];
            entries[i] = member;
            values[i] = get_value(member);
            type = -1;
            switch (member->kind_14) {
            case 0:
                type = 8;
                break;
            case 1:
                type = 9;
                break;
            case 2:
                type = 10;
                break;
            case 3:
                if (rank_ready()) {
                    type = 13;
                } else {
                    type = 11;
                }
                break;
            }
            types[i] = type;
            flags[i] = 0;
            if (values[i] <= limit) {
                if (!already_used(i)) {
                    switch (member_kind(roster, i)) {
                    case 3:
                        if (found) {
                            flags[i] = 1;
                        }
                        break;
                    default:
                        flags[i] = 1;
                        break;
                    }
                }
            }
        }
    }
    mask = get_mask(flags);
    ship_battle_list_copy_row_entries(entries);
    ship_battle_list_copy_row_values(values);
    ship_battle_list_copy_row_icons(types);
    ship_battle_list_set_row_mask((s8)mask);
}

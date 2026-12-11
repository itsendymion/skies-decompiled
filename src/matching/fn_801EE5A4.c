typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct PartyMemberDeriveNumbersMember {
    u8 pad_00[0x0B];
    s8 level_0B;
    u8 pad_0C[0x04];
    s16 weapon_10;
    s16 armor_12;
    s16 accessory_14;
    u8 pad_16[0x04];
    s16 max_hp_1A;
    s16 mp_1C;
    s16 max_mp_1E;
    u8 pad_20[0x04];
    s32 exp_24;
    u8 pad_28[0x0C];
    s8 skill_level_34[6];
    s16 stats_3A[5];
    s32 skill_exp_44[6];
} PartyMemberDeriveNumbersMember;

typedef struct PartyMemberDeriveNumbersDerived {
    s16 value_00;
    u8 pad_02[0x02];
    s16 max_hp_04;
    s16 mp_06;
    s16 max_mp_08;
    s16 value_0A;
    s16 value_0C;
    s16 value_0E;
    u8 pad_10[0x04];
    s32 flags_14;
    s32 next_exp_18;
    s16 values_1C[6];
    s16 values_28[16];
    s16 stats_48[5];
    u8 pad_52[0x0E];
    s32 next_skill_exp_60[6];
} PartyMemberDeriveNumbersDerived;

typedef struct PartyMemberDeriveNumbersGrowth {
    u8 pad_00[0x24];
    s16 value_24;
    u8 pad_26[0x0E];
    s16 values_34[6];
    s16 values_40[16];
    u8 pad_60[0x38];
} PartyMemberDeriveNumbersGrowth;

typedef struct PartyMemberDeriveNumbersTables {
    s32 exp[6][99];
    s16 skill_exp[6][6][6];
} PartyMemberDeriveNumbersTables;

typedef struct PartyMemberDeriveNumbersEntry {
    s8 key;
    u8 pad_01;
    s16 value;
} PartyMemberDeriveNumbersEntry;

typedef struct PartyMemberDeriveNumbersItem {
    u8 pad_00[0x18];
    PartyMemberDeriveNumbersEntry entries[4];
} PartyMemberDeriveNumbersItem;

extern PartyMemberDeriveNumbersMember game_progress[];
extern u8 party_derived_stats[];
extern PartyMemberDeriveNumbersGrowth character_records[];
extern PartyMemberDeriveNumbersItem armor_records[];
extern PartyMemberDeriveNumbersItem accessory_records[];
extern PartyMemberDeriveNumbersTables *growth_tables;

extern s32 inventory_item_value_by_kind(s32 item, s32 kind);
extern void party_member_fill_stats(PartyMemberDeriveNumbersDerived *stats, s32 index);

static inline s16 SumEquipBonus(s32 index, s32 kind)
{
    s16 total = 0;

    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, kind);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, kind);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, kind);
    }
    return total;
}

static inline s8 FindItemValue(PartyMemberDeriveNumbersEntry *entries, s32 key)
{
    s8 value = -1;
    s32 i;
    PartyMemberDeriveNumbersEntry *entry;

    entry = entries;
    i = 0;
    do {
        if (entry->key == key) {
            value = entry->value;
            break;
        }
        i++;
        entry++;
    } while (i < 4);
    return value;
}

static inline void ApplyAccessoryBytes(u8 *state, s32 accessory)
{
    PartyMemberDeriveNumbersEntry *entries;
    s8 value;

    entries = accessory_records[accessory - 0xA0].entries;
    value = FindItemValue(entries, 0x50);
    if (value != -1) {
        ((s8 *)state)[0x2D5] = value;
    }
    value = FindItemValue(entries, 0x52);
    if (value != -1) {
        ((s8 *)state)[0x2D6] = value;
    }
    value = FindItemValue(entries, 0x51);
    if (value != -1) {
        ((s8 *)state)[0x2D7] = value;
    }
    value = FindItemValue(entries, 0x53);
    if (value != -1) {
        ((s8 *)state)[0x2D8] = value;
    }
    value = FindItemValue(entries, 0x54);
    if (value != -1) {
        ((s8 *)state)[0x2D9] = value;
    }
}

static inline s32 HasItemKey44(PartyMemberDeriveNumbersMember *member)
{
    s32 i;

    if (member->armor_12 != -1) {
        for (i = 0; i < 4; i++) {
            if (armor_records[member->armor_12 - 0x50].entries[i].key == 0x44) {
                return 1;
            }
        }
    }
    if (member->accessory_14 != -1) {
        for (i = 0; i < 4; i++) {
            if (accessory_records[member->accessory_14 - 0xA0].entries[i].key == 0x44) {
                return 1;
            }
        }
    }
    return 0;
}

void party_member_derive_numbers(s32 index)
{
    PartyMemberDeriveNumbersMember *member = &game_progress[index];
    u8 *state = party_derived_stats;
    PartyMemberDeriveNumbersDerived *stats = (PartyMemberDeriveNumbersDerived *)(state + index * 0x78);
    PartyMemberDeriveNumbersGrowth *growth = &character_records[index];
    s32 *flags;
    s32 i;
    s16 (*skill)[6];
    s8 value;

    stats->next_exp_18 = growth_tables->exp[index][member->level_0B] - member->exp_24;
    skill = growth_tables->skill_exp[index];
    for (i = 0; i < 6; i++) {
        stats->next_skill_exp_60[i] = skill[i][member->skill_level_34[i]] - member->skill_exp_44[i];
    }

    stats->value_00 = SumEquipBonus(index, 0x48);

    stats->max_hp_04 = member->max_hp_1A;
    stats->max_hp_04 += SumEquipBonus(index, 0x4C);
    if (stats->max_hp_04 > 9999) {
        stats->max_hp_04 = 9999;
    }

    stats->max_mp_08 = member->max_mp_1E;
    stats->max_mp_08 += SumEquipBonus(index, 0x4B);

    stats->mp_06 = member->mp_1C;
    stats->mp_06 += SumEquipBonus(index, 0x4A);
    if (stats->mp_06 > stats->max_mp_08) {
        stats->mp_06 = stats->max_mp_08;
    }

    stats->value_0E = growth->value_24;
    stats->value_0E += SumEquipBonus(index, 0x49);

    i = 0;
    do {
        stats->values_1C[i] = growth->values_34[i];
        stats->values_1C[i] += SumEquipBonus(index, i + 0x20);
        i++;
    } while (i < 6);

    i = 0;
    do {
        stats->values_28[i] = growth->values_40[i];
        stats->values_28[i] += SumEquipBonus(index, i + 0x30);
        i++;
    } while (i < 16);

    i = 0;
    do {
        stats->stats_48[i] = member->stats_3A[i];
        stats->stats_48[i] += SumEquipBonus(index, i);
        if (stats->stats_48[i] > 999) {
            stats->stats_48[i] = 999;
        }
        i++;
    } while (i < 5);

    party_member_fill_stats(stats, index);

    ApplyAccessoryBytes(state, game_progress[index].accessory_14);

    flags = &stats->flags_14;
    *flags &= 0xFFF8FFB3;
    *flags &= 0xFFFEFFFF;
    if (HasItemKey44(member)) {
        *flags |= 0x10000;
    }

    if (SumEquipBonus(index, 0x40) != 0) {
        *flags |= 0x8;
    }

    if (SumEquipBonus(index, 0x41) != 0) {
        *flags |= 0x4;
    }

    if (SumEquipBonus(index, 0x42) != 0) {
        *flags |= 0x40;
    }

    value = SumEquipBonus(index, 0x4E);
    if (value != 0) {
        *flags |= 0x40000;
        stats->value_0A = value;
    }

    stats->value_0C = 0;
    value = SumEquipBonus(index, 0x4D);
    if (value != 0) {
        *flags |= 0x20000;
        stats->value_0C = value;
    }

    value = SumEquipBonus(index, 0x4F);
    i = 0;
    do {
        stats->values_28[i] += value;
        i++;
    } while (i < 16);
}

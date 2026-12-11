typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattlePartyMemberRecomputeStatsMember {
    s16 hp_max_00;
    s16 hp_bonus_02;
    u8 pad_04[4];
    s16 mp_max_08;
    s16 mp_bonus_0A;
    u8 pad_0C[0x10];
    u32 flags_1C;
    u32 status_20;
    u8 pad_24[4];
    s16 values_28[6];
    s16 bonus_34[6];
    s16 resist_40[16];
    s16 resist_bonus_60[16];
    s16 stats_80[5];
    s16 stat_bonus_8A[5];
    s16 derived_94[5];
    s16 pad_9E;
    s16 derived_bonus_A0[5];
    u8 pad_AA[0x0C];
    s16 class_B6;
    s8 hp_grow_B8;
    u8 pad_B9;
    s16 mp_grow_BA;
    s16 value_base_BC[6];
    s16 resist_base_C8[16];
    s16 stat_base_E8[5];
    s16 derived_base_F2[5];
    u8 pad_FC[6];
    s16 accessory_102;
    s16 accessory_104;
    u8 pad_106[4];
    s16 regen_10A;
    s16 drain_10C;
} BattlePartyMemberRecomputeStatsMember;

typedef struct BattlePartyMemberRecomputeStatsClass {
    u8 pad_00[0x1C];
    s16 stat_1C;
    u8 pad_1E[0x1C];
    s16 growth_3A[5];
    u8 pad_44[0x18];
} BattlePartyMemberRecomputeStatsClass;

typedef struct BattlePartyMemberRecomputeStatsParty {
    BattlePartyMemberRecomputeStatsClass classes_000[8];
    u8 pad_2E0[0x48];
    s8 class_328[4];
} BattlePartyMemberRecomputeStatsParty;

typedef struct BattlePartyMemberRecomputeStatsBase {
    u8 pad_00[0x24];
    s16 mp_24;
    u8 pad_26[0x0E];
    s16 values_34[6];
    s16 resist_40[16];
    u8 pad_60[0x38];
} BattlePartyMemberRecomputeStatsBase;

typedef struct BattlePartyMemberRecomputeStatsRecord {
    s8 key_00;
    u8 pad_01;
    s16 value_02;
} BattlePartyMemberRecomputeStatsRecord;

typedef struct BattlePartyMemberRecomputeStatsWeapon {
    u8 pad_00[0x18];
    s16 attack_18;
    s16 hit_1A;
    BattlePartyMemberRecomputeStatsRecord entries_1C[1];
} BattlePartyMemberRecomputeStatsWeapon;

typedef struct BattlePartyMemberRecomputeStatsSkills {
    u8 pad_00[2];
    s8 skill_02;
    s8 skill_03;
} BattlePartyMemberRecomputeStatsSkills;

typedef struct BattlePartyMemberRecomputeStatsLevel {
    u8 pad_00[6];
    s16 attack_06;
    u8 pad_08[0x70];
} BattlePartyMemberRecomputeStatsLevel;

extern BattlePartyMemberRecomputeStatsMember *battle_members[];
extern BattlePartyMemberRecomputeStatsParty game_progress;
extern const BattlePartyMemberRecomputeStatsBase character_records[];
extern BattlePartyMemberRecomputeStatsWeapon weapon_records[];
extern BattlePartyMemberRecomputeStatsLevel party_derived_stats[];
extern BattlePartyMemberRecomputeStatsSkills *party_spirit;

extern s8 inventory_equipment_value_by_key(s16 item, s32 kind);
extern s32 inventory_item_value_by_kind(s32 item, s32 kind);
extern s32 inventory_record_value_for_key(BattlePartyMemberRecomputeStatsRecord *record, s32 key);

static inline s32 accessory_bonus(s32 member, s32 kind)
{
    s32 sum = 0;
    s32 item;

    item = (u8)battle_members[member]->accessory_102;
    if (item != -1) {
        sum = inventory_item_value_by_kind(item, kind);
    }
    item = (u8)battle_members[member]->accessory_104;
    if (item != -1) {
        sum = (s16)(sum + inventory_item_value_by_kind(item, kind));
    }
    return sum;
}

static inline s32 weapon_bonus(s32 member, s32 kind)
{
    return inventory_record_value_for_key(weapon_records[(u8)battle_members[member]->class_B6].entries_1C, kind);
}

static inline s32 base_value(const BattlePartyMemberRecomputeStatsBase *base, s32 index)
{
    return base->values_34[index];
}

void battle_party_member_recompute_stats(s32 member)
{
    BattlePartyMemberRecomputeStatsMember *record;
    BattlePartyMemberRecomputeStatsClass *class_info;
    const BattlePartyMemberRecomputeStatsBase *base;
    s32 kind;
    s32 i;
    s32 j;
    s32 sum;
    s32 value;
    s32 total;
    s32 stat;
    s32 mp_bonus;

    kind = game_progress.class_328[member];
    record = battle_members[member];
    base = &character_records[kind];
    class_info = &game_progress.classes_000[kind];
    party_spirit->skill_03 = -1;
    for (i = 0; i <= 3; i++) {
        if (battle_members[i] != 0) {
            value = inventory_equipment_value_by_key(battle_members[i]->accessory_104, 0x53);
            if (value != -1) {
                party_spirit->skill_03 = value;
            }
        }
    }
    party_spirit->skill_02 = -1;
    for (j = 0; j <= 3; j++) {
        if (battle_members[j] != 0) {
            value = inventory_equipment_value_by_key(battle_members[j]->accessory_104, 0x51);
            if (value != -1) {
                party_spirit->skill_02 = value;
            }
        }
    }

    record->status_20 &= 0xFFF8FFB3;
    if ((s16)accessory_bonus(member, 0x40) != 0) {
        record->status_20 |= 8;
    }
    party_derived_stats[kind].attack_06 = game_progress.classes_000[kind].stat_1C;
    if ((s16)accessory_bonus(member, 0x44) != 0) {
        record->status_20 |= 0x10000U;
        party_derived_stats[kind].attack_06 = 0;
    }
    if ((s16)accessory_bonus(member, 0x41) != 0) {
        record->status_20 |= 4;
    }
    if ((s16)accessory_bonus(member, 0x42) != 0) {
        record->status_20 |= 0x40;
    }
    record->regen_10A = 0;
    sum = accessory_bonus((s8)member, 0x4E);
    if ((s16)sum != 0) {
        record->status_20 |= 0x40000U;
        record->regen_10A = sum;
    }
    record->drain_10C = 0;
    sum = accessory_bonus(member, 0x4D);
    if ((s16)sum != 0) {
        record->status_20 |= 0x20000U;
        record->drain_10C = sum;
    }
    record->hp_grow_B8 = accessory_bonus(member, 0x4E);
    record->hp_max_00 = record->hp_grow_B8 + record->hp_bonus_02;
    record->mp_grow_BA = base->mp_24;
    record->mp_grow_BA += accessory_bonus(member, 0x49);
    record->mp_max_08 = record->mp_grow_BA + record->mp_bonus_0A;

    for (j = 0; j < 6; j++) {
        stat = base_value(base, j);
        total = stat + accessory_bonus(member, j + 0x20);
        total += weapon_bonus(member, j + 0x20);
        record->value_base_BC[j] = total;
        stat = total;
        stat += record->bonus_34[j];
        record->values_28[j] = stat;
    }
    for (i = 0; i < 16; i++) {
        value = base->resist_40[i];
        total = value + accessory_bonus(member, i + 0x30);
        total += weapon_bonus(member, i + 0x30);
        record->resist_base_C8[i] = total;
        record->resist_40[i] = total + record->resist_bonus_60[i];
    }
    for (i = 0; i < 5; i++) {
        total = class_info->growth_3A[i];
        total += accessory_bonus(member, i);
        total += weapon_bonus(member, i);
        record->stat_base_E8[i] = total;
        record->stats_80[i] = total + record->stat_bonus_8A[i];
        if (record->stats_80[i] > 999) {
            record->stats_80[i] = 999;
        }
    }
    total = record->stat_base_E8[0];
    total += accessory_bonus(member, 0x10);
    total += weapon_bonus(member, 0x10);
    total += weapon_records[(u8)battle_members[member]->class_B6].attack_18;
    record->derived_base_F2[0] = total;
    record->derived_94[0] = total + record->derived_bonus_A0[0];
    if (record->derived_94[0] > 999) {
        record->derived_94[0] = 999;
    }
    total = record->stat_base_E8[2];
    total += accessory_bonus(member, 0x11);
    total += weapon_bonus(member, 0x11);
    record->derived_base_F2[1] = total;
    record->derived_94[1] = total + record->derived_bonus_A0[1];
    if (record->derived_94[1] > 999) {
        record->derived_94[1] = 999;
    }
    total = record->stat_base_E8[2];
    total += accessory_bonus(member, 0x12);
    total += weapon_bonus(member, 0x12);
    record->derived_base_F2[2] = total;
    record->derived_94[2] = total + record->derived_bonus_A0[2];
    if (record->derived_94[2] > 999) {
        record->derived_94[2] = 999;
    }
    stat = weapon_records[(u8)battle_members[member]->class_B6].hit_1A;
    total = stat + accessory_bonus(member, 0x13);
    total += weapon_bonus(member, 0x13);
    record->derived_base_F2[3] = total;
    record->derived_94[3] = total + record->derived_bonus_A0[3];
    if (record->derived_94[3] > 999) {
        record->derived_94[3] = 999;
    }
    total = record->stat_base_E8[3];
    total += accessory_bonus(member, 0x14);
    total += weapon_bonus(member, 0x14);
    record->derived_base_F2[4] = total;
    record->derived_94[4] = total + record->derived_bonus_A0[4];
    if (record->derived_94[4] > 999) {
        record->derived_94[4] = 999;
    }

    if (record->status_20 & 8) {
        battle_members[member]->flags_1C |= 8;
    }
    if (record->status_20 & 4) {
        battle_members[member]->flags_1C |= 4;
    }
    if (record->status_20 & 0x10) {
        battle_members[member]->flags_1C |= 0x10;
    }
    if (record->status_20 & 0x40) {
        battle_members[member]->flags_1C |= 0x40;
        for (i = 0; i < 16; i++) {
            record->resist_40[i] = 0;
        }
    }
    if (record->status_20 & 0x40000) {
        battle_members[member]->flags_1C |= 0x40000U;
    }
    if (record->status_20 & 0x20000) {
        battle_members[member]->flags_1C |= 0x20000U;
    }
    total = (s8)accessory_bonus(member, 0x4F);
    mp_bonus = weapon_bonus(member, 0x4F);
    total += mp_bonus;
    i = 0;
    do {
        record->resist_base_C8[i] += total;
        record->resist_40[i] += total;
        i++;
    } while (i < 16);
}

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct BattleMemberInitPartyRecord {
    s16 state_00;
    u8 visible_02;
    u8 pad_03[0x07];
    s16 field_0A;
    s16 field_0C;
    s16 rank_0E;
    u8 pad_10[0x04];
    u32 flags_14;
    u8 pad_18[0x04];
    s16 values_1C[6];
    s16 resistances_28[16];
    s16 stats_48[5];
    s16 extras_52[6];
    u8 pad_5E[0x1A];
} BattleMemberInitPartyRecord;

typedef struct BattleMemberInitPartyClass {
    u8 pad_00[0x0C];
    u8 field_0C;
    u8 field_0D;
    u8 field_0E;
    u8 field_0F;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    u8 pad_16[0x02];
    s16 value_18;
    s16 value_1A;
    u8 pad_1C[0x04];
    s16 field_20;
    s16 field_22;
} BattleMemberInitPartyClass;

typedef struct BattleMemberInitPartyBase {
    u8 pad_00[0x0D];
    u8 kind_0D;
    u8 element_0E;
    u8 pad_0F[0x09];
    s16 level_18;
    u8 pad_1A[0x16];
    f32 scale_30;
    u8 pad_34[0x64];
} BattleMemberInitPartyBase;

typedef struct BattleMemberInitPartyMember {
    s16 state_00;
    s16 timer_02;
    u8 flag_04;
    u8 visible_05;
    u8 flag_06;
    u8 pad_07;
    s16 rank_08;
    s16 field_0A;
    s16 field_0C;
    s16 field_0E;
    u8 pad_10[0x04];
    s32 value_14;
    s32 value_18;
    u32 flags_1C;
    u32 base_flags_20;
    u8 pad_24[0x04];
    s16 values_28[6];
    s16 value_bonus_34[6];
    s16 resistances_40[16];
    s16 resistance_bonus_60[16];
    s16 stats_80[5];
    s16 stat_bonus_8A[5];
    s16 extras_94[6];
    s16 extra_bonus_A0[6];
    u8 kind_AC;
    u8 element_AD;
    s16 level_AE;
    f32 scale_B0;
    s16 field_B4;
    s16 field_B6;
    u8 flag_B8;
    u8 flag_B9;
    s16 base_rank_BA;
    s16 base_values_BC[6];
    s16 base_resistances_C8[16];
    s16 base_stats_E8[5];
    s16 base_extras_F2[6];
    u8 field_FE;
    u8 field_FF;
    u8 field_100;
    u8 pad_101;
    s16 field_102;
    s16 field_104;
    u8 field_106;
    u8 pad_107;
    s16 field_108;
    s16 field_10A;
    s16 field_10C;
    u8 pad_10E[0x02];
    BattleMemberInitPartyBase *base_110;
} BattleMemberInitPartyMember;

extern BattleMemberInitPartyRecord party_derived_stats[];
extern u8 game_progress[];
extern BattleMemberInitPartyBase character_records[];

void battle_member_init_party(s8 kind, BattleMemberInitPartyMember *member)
{
    BattleMemberInitPartyRecord *record;
    BattleMemberInitPartyClass *class_info;
    BattleMemberInitPartyBase *base;
    s32 i;
    s8 kind_value;
    u8 element;
    s16 level;
    f32 scale;

    record = party_derived_stats + kind;
    class_info = (BattleMemberInitPartyClass *)&game_progress[kind * 0x5C];
    base = &character_records[kind];
    member->flag_B8 = record->state_00;
    member->state_00 = (s8)record->state_00;
    member->timer_02 = 0;
    member->flag_04 = 0;
    member->flag_B9 = record->visible_02;
    member->visible_05 = record->visible_02;
    member->flag_06 = 0;
    member->value_14 = class_info->value_18;
    member->value_18 = class_info->value_1A;
    member->base_rank_BA = record->rank_0E;
    member->rank_08 = record->rank_0E;
    member->field_0A = 0;
    member->field_0C = 0;
    member->field_0E = 0;
    i = 0;
    do {
        member->base_values_BC[i] = record->values_1C[i];
        member->values_28[i] = record->values_1C[i];
        member->value_bonus_34[i] = 0;
        i++;
    } while (i < 6);
    i = 0;
    do {
        member->base_resistances_C8[i] = record->resistances_28[i];
        member->resistances_40[i] = record->resistances_28[i];
        member->resistance_bonus_60[i] = 0;
        i++;
    } while (i < 16);
    i = 0;
    do {
        member->base_stats_E8[i] = record->stats_48[i];
        member->stats_80[i] = record->stats_48[i];
        member->stat_bonus_8A[i] = 0;
        i++;
    } while (i < 5);
    i = 0;
    do {
        member->base_extras_F2[i] = record->extras_52[i];
        member->extras_94[i] = record->extras_52[i];
        member->extra_bonus_A0[i] = 0;
        i++;
    } while (i < 6);
    /* The base kind and element are read as signed/unsigned bytes ahead of the
     * stores, as retail does. */
    kind_value = base->kind_0D;
    element = base->element_0E;
    member->kind_AC = kind_value;
    level = base->level_18;
    member->element_AD = element;
    scale = base->scale_30;
    member->level_AE = level;
    member->field_B4 = class_info->field_20;
    member->field_B6 = class_info->field_10;
    member->flags_1C = record->flags_14;
    member->base_flags_20 = record->flags_14;
    member->field_10A = record->field_0A;
    member->field_10C = record->field_0C;
    member->scale_B0 = scale;
    member->field_FE = class_info->field_0D;
    member->field_FF = class_info->field_0E;
    member->field_100 = class_info->field_0F;
    member->field_102 = class_info->field_12;
    member->field_104 = class_info->field_14;
    member->field_106 = class_info->field_0C;
    member->field_108 = class_info->field_22;
    member->base_110 = base;
}

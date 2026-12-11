typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct BattleMemberInitEnemyConfig {
    u8 pad_00[0x15];
    u8 kind_15;
    u8 element_16;
    u8 pad_17[0x03];
    s16 level_1A;
    s16 rank_1C;
    u8 pad_1E[0x06];
    u32 flags_24;
    f32 scale_28;
    s16 values_2C[6];
    s16 resistances_38[16];
    u8 pad_58[0x04];
    s16 stats_5C[5];
    s16 extras_66[6];
} BattleMemberInitEnemyConfig;

typedef struct BattleMemberInitEnemyMember {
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
    u32 field_10;
    u32 flags_14;
    u32 base_flags_18;
    u32 field_1C;
    u8 pad_20[0x08];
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
    u8 pad_FE[0x0C];
    s16 field_10A;
    s16 field_10C;
    u8 pad_10E[0x02];
    BattleMemberInitEnemyConfig *config_110;
} BattleMemberInitEnemyMember;

void battle_member_init_enemy(BattleMemberInitEnemyMember *member, BattleMemberInitEnemyConfig *config)
{
    s32 i;

    member->state_00 = 0;
    member->flag_B8 = 0;
    member->timer_02 = 0;
    member->flag_04 = 0;
    member->visible_05 = 1;
    member->flag_B9 = 1;
    member->flag_06 = 0;
    member->flags_14 = config->flags_24;
    member->base_flags_18 = config->flags_24;
    member->base_rank_BA = config->rank_1C;
    member->rank_08 = config->rank_1C;
    member->field_0A = 0;
    member->field_0C = 0;
    member->field_0E = 0;
    i = 0;
    do {
        member->base_values_BC[i] = config->values_2C[i];
        member->values_28[i] = config->values_2C[i];
        member->value_bonus_34[i] = 0;
        i++;
    } while (i < 6);
    i = 0;
    do {
        member->base_resistances_C8[i] = config->resistances_38[i];
        member->resistances_40[i] = config->resistances_38[i];
        member->resistance_bonus_60[i] = 0;
        i++;
    } while (i < 16);
    i = 0;
    do {
        member->base_stats_E8[i] = config->stats_5C[i];
        member->stats_80[i] = config->stats_5C[i];
        member->stat_bonus_8A[i] = 0;
        i++;
    } while (i < 5);
    i = 0;
    do {
        member->base_extras_F2[i] = config->extras_66[i];
        member->extras_94[i] = config->extras_66[i];
        member->extra_bonus_A0[i] = 0;
        i++;
    } while (i < 6);
    member->kind_AC = config->kind_15;
    member->element_AD = config->element_16;
    member->level_AE = config->level_1A;
    member->field_B4 = 0;
    member->field_B6 = 0;
    member->field_10 = 0;
    member->field_1C = 0;
    member->scale_B0 = config->scale_28;
    member->field_10A = 0;
    member->field_10C = 0;
    member->config_110 = config;
}

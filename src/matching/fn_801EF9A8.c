typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct PartyMemberResetFromGrowthMember {
    char name_00[0x0B];
    s8 level_0B;
    u8 value_0C;
    s8 hp_0D;
    s8 hp_max_0E;
    u8 value_0F;
    u8 pad_10[0x06];
    s16 value_16;
    s16 mp_18;
    s16 mp_max_1A;
    s16 first_1C;
    s16 second_1E;
    s16 value_20;
    s16 value_22;
    s32 exp_24;
    f32 hp_growth_28;
    u8 flags_2C[8];
    u8 pad_34[0x06];
    s16 stats_3A[5];
    s32 skill_exp_44[6];
} PartyMemberResetFromGrowthMember;

typedef struct PartyMemberResetFromGrowthGrowth {
    char name_00[0x0B];
    u8 pad_0B[0x04];
    s8 hp_0F;
    u8 value_10;
    u8 pad_11[0x09];
    s16 mp_1A;
    s16 mp_max_1C;
    u8 pad_1E[0x0A];
    s32 exp_28;
    u8 pad_2C[0x34];
    s16 base_60[5];
    u8 pad_6A[0x16];
    s32 skill_exp_80[6];
} PartyMemberResetFromGrowthGrowth;

extern PartyMemberResetFromGrowthMember game_progress[];
extern const PartyMemberResetFromGrowthGrowth character_records[];
extern const s8 level_pairs[][2];

extern void party_member_rebuild_growth(s32 index);

void party_member_reset_from_growth(s32 member)
{
    PartyMemberResetFromGrowthMember *record = &game_progress[member];
    const PartyMemberResetFromGrowthGrowth *growth = &character_records[member];
    s32 i;

    for (i = 0; i < 0x0B; i++) {
        record->name_00[i] = growth->name_00[i];
    }
    record->value_0C = 0;
    record->hp_0D = growth->hp_0F;
    record->hp_max_0E = growth->hp_0F;
    record->hp_growth_28 = growth->hp_0F;
    record->value_0F = growth->value_10;
    record->value_16 = 0;
    record->mp_18 = growth->mp_1A;
    record->mp_max_1A = growth->mp_max_1C;
    record->first_1C = level_pairs[member * 0x63][0];
    record->second_1E = level_pairs[member * 0x63][1];
    record->value_20 = 1;
    record->value_22 = 0;
    i = 0;
    do {
        record->stats_3A[i] = growth->base_60[i];
        i++;
    } while (i < 5);
    for (i = 0; i < 8; i++) {
        record->flags_2C[i] = 0;
    }
    record->exp_24 = growth->exp_28;
    i = 0;
    do {
        record->skill_exp_44[i] = growth->skill_exp_80[i];
        i++;
    } while (i < 6);
    party_member_rebuild_growth(member);
}

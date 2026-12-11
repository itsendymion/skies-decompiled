typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleRollCrossSideStatusEffectBytes {
    s8 result;
    s8 coefficient;
    s8 threshold;
} BattleRollCrossSideStatusEffectBytes;

typedef struct BattleRollCrossSideStatusChild {
    u8 pad_00[0x58];
    BattleRollCrossSideStatusEffectBytes effect;
} BattleRollCrossSideStatusChild;

typedef struct BattleRollCrossSideStatusRecord {
    u8 pad_00[0x14];
    s32 value_14;
    u8 pad_18[4];
    u32 flags_1C;
    s16 values_20[0x10];
    s16 values_40[0x2A];
    s16 value_94;
    s16 value_96;
    u8 pad_98[0x1E];
    s16 value_B6;
    u8 pad_B8[0x58];
    BattleRollCrossSideStatusChild *child_110;
} BattleRollCrossSideStatusRecord;

typedef struct BattleRollCrossSideStatusRow {
    u8 pad_00[9];
    s8 value_09;
    u8 pad_0A[0x16];
} BattleRollCrossSideStatusRow;

extern BattleRollCrossSideStatusRecord *battle_members[];
extern BattleRollCrossSideStatusRow battle_command_records[];
typedef struct BattleRollCrossSideStatusItem {
    u8 pad_00[0x15];
    s8 effect_15;
    u8 pad_16[0xA];
} BattleRollCrossSideStatusItem;

typedef struct BattleRollCrossSideStatusEffect {
    u8 pad_00[0x11];
    BattleRollCrossSideStatusEffectBytes effect;
} BattleRollCrossSideStatusEffect;

extern BattleRollCrossSideStatusItem weapon_records[];
extern BattleRollCrossSideStatusEffect battle_status_effects[];
extern f32 lbl_80348188;
extern u32 game_rand(void);

static inline s32 exceeds(s16 amount, s8 limit) { return amount > limit ? 1 : 0; }

static inline s32 effect_succeeds(BattleRollCrossSideStatusRecord *source, BattleRollCrossSideStatusRecord *target,
                                  BattleRollCrossSideStatusEffectBytes *effect)
{
    s16 coefficient;
    s32 limit;
    s16 target_amount;
    s16 source_amount;
    s16 scaled;
    s16 chance;

    limit = effect->threshold;
    target_amount = target->value_96;
    source_amount = source->value_94;
    coefficient = target->values_40[effect->coefficient];
    chance = (s16)((s32)game_rand() % 100);
    if (chance >= 90) {
        chance = 100;
    }
    if (chance < 10) {
        chance = 0;
    }
    if (target_amount == 0) target_amount = 1;
    scaled = (s16)(((f32)coefficient / lbl_80348188) *
                   (f32)(source_amount * chance) /
                   (f32)target_amount);
    return exceeds(scaled, limit);
}

s8 battle_roll_cross_side_status(s16 index, s16 target_index, s32 unused_value)
{
    BattleRollCrossSideStatusRecord *source;
    BattleRollCrossSideStatusRecord *target;
    s32 value;
    BattleRollCrossSideStatusChild *child;
    s8 slot;

    value = -1;

    source = battle_members[index];
    target = battle_members[target_index];

    if (target_index >= 4 && index < 4) {
        slot = weapon_records[source->value_B6].effect_15;
        if (slot != -1) {
            value = battle_status_effects[slot].effect.result;
            if (effect_succeeds(source, target, &battle_status_effects[slot].effect) == 1) {
                battle_command_records[target_index].value_09 = value;
            } else value = -1;
        }
    } else if (target_index < 4 && index >= 4) {
        s32 limit;
        s16 source_amount;
        s16 target_amount;
        s16 coefficient;
        s16 chance;
        s16 scaled;

        child = source->child_110;
        value = child->effect.result;
        slot = value;
        if (slot != -1) {
            limit = child->effect.threshold;
            target_amount = target->value_96;
            source_amount = source->value_94;
            coefficient = target->values_40[child->effect.coefficient];
            chance = (s16)((s32)game_rand() % 100);
            if (chance >= 90) {
                chance = 100;
            }
            if (chance < 10) {
                chance = 0;
            }
            if (target_amount == 0) target_amount = 1;
            scaled = (s16)(((f32)coefficient / lbl_80348188) *
                           (f32)(source_amount * chance) /
                           (f32)target_amount);
            if (exceeds(scaled, limit) == 1) {
                battle_command_records[target_index].value_09 = value;
            } else value = -1;
        }
    }

    if ((battle_members[target_index]->flags_1C & 0x40) != 0) {
        switch (value) {
        case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 14:
        case 26:case 62:case 68:case 69:case 70:case 71:case 72:case 73:
            value = -1;break;
        }
    }

    battle_command_records[target_index].value_09 = value;
    return value;
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleAttackPowerAndHitSub {
    u8 pad_00[0x17];
    s8 level_17;
} BattleAttackPowerAndHitSub;

typedef struct BattleAttackPowerAndHitActor {
    u8 pad_00[0x94];
    s16 attack_94;
    s16 defense_96;
    u8 pad_98[0x68];
    s8 level_100;
    u8 pad_101[0x0F];
    BattleAttackPowerAndHitSub *sub_110;
} BattleAttackPowerAndHitActor;

typedef struct BattleAttackPowerAndHitItem {
    u8 pad_00[0x1A];
    s16 bonus_1A;
    u8 pad_1C[0x06];
} BattleAttackPowerAndHitItem;

extern BattleAttackPowerAndHitActor *battle_members[];
extern u8 game_progress[];
extern BattleAttackPowerAndHitItem vyse_titles[];

extern s8 party_work_out_vyse_title(void);
extern s32 battle_roll_scaled_amount(s32 power, s32 level, BattleAttackPowerAndHitActor *attacker, BattleAttackPowerAndHitActor *target);

s16 battle_attack_power_and_hit(s16 attacker, s16 target, s32 kind, s32 mode)
{
    BattleAttackPowerAndHitActor **actors;
    s32 power;
    BattleAttackPowerAndHitActor *self;
    BattleAttackPowerAndHitActor *other;
    s16 defense;
    s32 level;
    s32 result;

    if (kind == 0) {
        return 0;
    }
    if (kind == 4) {
        return 0;
    }
    actors = battle_members;
    self = actors[attacker];
    other = actors[target];
    power = self->attack_94;
    if (attacker <= 3 && (s8)game_progress[0x328 + attacker] == 0) {
        power += vyse_titles[(s8)party_work_out_vyse_title()].bonus_1A;
    }
    defense = other->defense_96;
    if (mode == 2) {
        defense = 0;
    }
    power = (s16)(power * 2 - defense);
    if (attacker < 4) {
        level = actors[attacker]->level_100;
    } else {
        level = self->sub_110->level_17;
    }
    result = battle_roll_scaled_amount((s16)power, (s16)level, self, other);
    if (mode == 2 && result == 0) {
        result = 1;
    }
    return result;
}

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn800696A8Result {
    u8 pad_00[0x3C];
    s32 damage_3C;
    u8 pad_40[0x04];
    s16 value_44;
} Fn800696A8Result;

typedef struct Fn800696A8Object {
    u8 pad_00[0x24];
    Fn800696A8Result *result_24;
} Fn800696A8Object;

typedef struct Fn800696A8Slot {
    u8 pad_00[0x06];
    s16 resource_06;
    u8 pad_08[0x18];
} Fn800696A8Slot;

typedef struct Fn800696A8Weapon {
    u8 pad_00[0x18];
    s8 magical_18;
    u8 pad_19[0x06];
    s8 resistance_1F;
    s8 threshold_20;
    u8 pad_21[0x0F];
} Fn800696A8Weapon;

typedef struct Fn800696A8Attack {
    u8 pad_00[0x1E];
    s8 source_stat_1E;
    s8 target_stat_1F;
    s8 resistance_20;
    s8 threshold_21;
    u8 pad_22[0x02];
} Fn800696A8Attack;

typedef struct Fn800696A8Item {
    u8 pad_00[0x20];
    s16 resistance_20;
    s16 threshold_22;
} Fn800696A8Item;

typedef struct Fn800696A8Actor {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0x20];
    s16 resistances_40[32];
    s16 stats_80[32];
} Fn800696A8Actor;

extern Fn800696A8Actor *battle_members[];
extern Fn800696A8Object *battle_piece_tasks[];
extern Fn800696A8Slot battle_command_records[];
extern Fn800696A8Weapon magic_records[];
extern Fn800696A8Attack enemy_moves[];
extern Fn800696A8Item item_records[];
extern s8 game_progress[];

extern s32 battle_randomised_threshold_check(s16 strength, s16 defense, s16 resistance, s16 threshold);

/* Stat indices 16 and above live six slots lower (the enemy/special stat block). */
static inline s16 actor_stat(Fn800696A8Actor *actor, s32 index)
{
    if (index < 16) {
        return actor->stats_80[index];
    }
    return actor->stats_80[index - 6];
}

/*
 * Resolves whether a status effect `value` lands on `target`. Targets flagged 0x40 are immune to effects
 * 3..14, 0x1A, 0x3E and 0x44..0x49 (value and damage set to -1). Kind 0 applies the effect directly; kinds 1
 * (weapon or enemy attack), 4 (item) and 5 (special attack) gather strength, defense, resistance and threshold
 * and roll battle_randomised_threshold_check, unless the attack has no source stat (always lands). Kinds 2, 3, 6 and others roll with
 * never-assigned inputs, as retail does.
 */
void battle_action_status_roll(s16 source, s16 target, s32 kind, s8 value)
{
    Fn800696A8Actor *defender;
    Fn800696A8Actor *attacker;
    s32 guaranteed;
    Fn800696A8Attack *attack;
    Fn800696A8Weapon *weapon;
    Fn800696A8Item *item;
    s16 strength, defense, resistance, threshold;

    if (battle_members[target]->flags_1C & 0x40) {
        switch (value) {
        case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14:
        case 0x1A: case 0x3E:
        case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
            battle_piece_tasks[target]->result_24->value_44 = -1;
            battle_piece_tasks[target]->result_24->damage_3C = -1;
            return;
        }
    }

    guaranteed = 0;
    defender = battle_members[target];
    attacker = battle_members[source];
    switch (kind) {
    case 1:
        if (source < 4) {
            weapon = &magic_records[battle_command_records[source].resource_06];
            if (weapon->magical_18 == 0) {
                if (value == 0x1B) {
                    strength = attacker->stats_80[3];
                    defense = strength;
                } else {
                    strength = attacker->stats_80[1];
                    defense = defender->stats_80[12];
                }
            } else if (game_progress[source + 0x328] == 2 || game_progress[source + 0x328] == 1) {
                strength = attacker->stats_80[1];
                defense = defender->stats_80[12];
            } else {
                strength = attacker->stats_80[10];
                defense = defender->stats_80[11];
            }
            if (weapon->resistance_1F == -1) {
                resistance = 10;
            } else {
                resistance = defender->resistances_40[weapon->resistance_1F];
            }
            threshold = weapon->threshold_20;
        } else {
            attack = &enemy_moves[battle_command_records[source].resource_06];
            if (attack->source_stat_1E == -1) {
                guaranteed = 1;
            } else {
                strength = actor_stat(attacker, attack->source_stat_1E);
                defense = actor_stat(defender, attack->target_stat_1F);
                if (attack->resistance_20 == -1) {
                    resistance = 0;
                } else {
                    resistance = defender->resistances_40[attack->resistance_20];
                }
                threshold = attack->threshold_21;
            }
        }
        break;
    case 4:
        item = &item_records[battle_command_records[source].resource_06 - 0xF0];
        strength = attacker->stats_80[3];
        defense = 20;
        if (value == 0x1B) {
            defense = strength;
        }
        if ((s8)item->resistance_20 == -1) {
            resistance = 10;
        } else {
            resistance = defender->resistances_40[(s8)item->resistance_20];
        }
        threshold = item->threshold_22;
        break;
    case 5:
        attack = &enemy_moves[(s16)(battle_command_records[source].resource_06 + 0x24)];
        if (attack->source_stat_1E == -1) {
            guaranteed = 1;
        } else {
            strength = actor_stat(attacker, attack->source_stat_1E);
            defense = actor_stat(defender, attack->target_stat_1F);
            if (attack->resistance_20 == -1) {
                resistance = 0;
            } else {
                resistance = defender->resistances_40[attack->resistance_20];
            }
            threshold = attack->threshold_21;
        }
        break;
    case 0:
        battle_piece_tasks[target]->result_24->value_44 = value;
        return;
    case 2:
        break;
    case 6:
        break;
    default:
        break;
    }

    if (guaranteed == 1) {
        battle_piece_tasks[target]->result_24->value_44 = value;
    } else if (battle_randomised_threshold_check(strength, defense, resistance, threshold) == 1) {
        battle_piece_tasks[target]->result_24->value_44 = value;
    } else {
        battle_piece_tasks[target]->result_24->value_44 = -1;
    }
    battle_piece_tasks[target]->result_24->damage_3C = -1;
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8006AFD0Profile {
    u8 pad_00[0x17];
    s8 element_17;
} Fn8006AFD0Profile;

typedef struct Fn8006AFD0Actor {
    u8 pad_00[0x14];
    s32 hp_14;
    u8 pad_18[0x6A];
    s16 attack_82;
    u8 pad_84[0x10];
    s16 magic_94;
    s16 magic_defense_96;
    s16 defense_98;
    u8 pad_9A[0x66];
    s8 element_100;
    u8 pad_101[0x0F];
    Fn8006AFD0Profile *profile_110;
} Fn8006AFD0Actor;

typedef struct Fn8006AFD0Result {
    u8 pad_00[0x3C];
    s32 damage_3C;
    u8 pad_40[4];
    s16 value_44;
} Fn8006AFD0Result;

typedef struct Fn8006AFD0Object {
    u8 pad_00[0x24];
    Fn8006AFD0Result *result_24;
} Fn8006AFD0Object;

typedef struct Fn8006AFD0Slot {
    u8 pad_00[6];
    s16 resource_06;
    u8 hit_08;
    u8 pad_09[0x17];
} Fn8006AFD0Slot;

typedef struct Fn8006AFD0Status {
    u8 pad_00[8];
    u8 state_08;
    u8 pad_09[7];
} Fn8006AFD0Status;

typedef struct Fn8006AFD0Weapon {
    u8 pad_00[0x11];
    s8 element_11;
    u8 pad_12[6];
    s8 magical_18;
    u8 pad_19[3];
    s16 power_1C;
    u8 pad_1E[0x12];
} Fn8006AFD0Weapon;

typedef struct Fn8006AFD0Attack {
    u8 pad_00[0x1A];
    s16 power_1A;
    s8 element_1C;
    s8 physical_1D;
    u8 pad_1E[6];
} Fn8006AFD0Attack;

typedef struct Fn8006AFD0Item {
    u8 pad_00[0x1C];
    s16 power_1C;
    s8 element_1E;
    s8 physical_1F;
    u8 pad_20[4];
} Fn8006AFD0Item;

typedef struct Fn8006AFD0Rank {
    u8 pad_00[0x1C];
    s16 bonus_1C;
    u8 pad_1E[4];
} Fn8006AFD0Rank;

typedef struct Fn8006AFD0Party {
    u8 pad_00[6];
    s16 level_06;
} Fn8006AFD0Party;

extern Fn8006AFD0Actor *battle_members[];
extern Fn8006AFD0Object *battle_piece_tasks[];
extern Fn8006AFD0Slot battle_command_records[];
extern Fn8006AFD0Status battle_slots[];
extern s8 game_progress[];
extern Fn8006AFD0Party *party_spirit;
extern Fn8006AFD0Weapon magic_records[];
extern Fn8006AFD0Attack enemy_moves[];
extern Fn8006AFD0Item item_records[];
extern Fn8006AFD0Rank vyse_titles[];

extern s32 battle_roll_scaled_amount(s32 power, s32 element, Fn8006AFD0Actor *attacker,
                       Fn8006AFD0Actor *defender);
extern s8 party_work_out_vyse_title(void);
extern s32 flags_count_set_of_22(void);

void battle_action_damage(s16 source, s16 target, s32 kind, s8 value)
{
    Fn8006AFD0Actor *attacker;
    Fn8006AFD0Actor *defender;
    s32 element;
    Fn8006AFD0Weapon *weapon;
    Fn8006AFD0Attack *attack;
    s32 strength;
    Fn8006AFD0Item *item;
    s16 style;
    s32 base;
    s32 sum;
    s32 stat;
    s32 flags;
    s32 power;
    s32 damage;

    attacker = battle_members[source];
    defender = battle_members[target];

    switch (kind) {
    case 1:
        if (source < 4) {
            weapon = &magic_records[battle_command_records[source].resource_06];
            style = game_progress[source + 0x328];
            element = weapon->element_11;
            if (element < 0 || element > 5) {
                element = battle_members[source]->element_100;
            }
            if (weapon->magical_18 == 0) {
                sum = attacker->attack_82;
                sum += weapon->power_1C;
                power = sum * 2 - defender->defense_98;
            } else if (style == 2 || style == 1) {
                sum = attacker->attack_82;
                sum += weapon->power_1C;
                power = sum * 2 - defender->defense_98;
            } else {
                base = attacker->magic_94;
                if (style == 0) {
                    base += vyse_titles[(s8)party_work_out_vyse_title()].bonus_1C;
                }
                sum = base * 2;
                power = sum - defender->magic_defense_96;
                power *= weapon->power_1C;
                power /= 10;
            }
        } else {
            attack = &enemy_moves[battle_command_records[source].resource_06];
            element = attack->element_1C;
            if (attack->physical_1D != 0) {
                sum = battle_members[source]->attack_82;
                sum += attack->power_1A;
                power = sum * 2 - defender->defense_98;
            } else {
                sum = battle_members[source]->magic_94 * 2;
                power = sum - defender->magic_defense_96;
                power *= attack->power_1A;
                power /= 10;
            }
        }
        break;
    case 3:
        element = magic_records[60].element_11;
        flags = flags_count_set_of_22();
        power = (s16)(party_spirit->level_06 * (u8)flags * 10);
        break;
    case 2:
        element = magic_records[61].element_11;
        power = party_spirit->level_06 * 100;
        break;
    case 4:
        item = &item_records[battle_command_records[source].resource_06 - 0xF0];
        strength = item->power_1C;
        element = item->element_1E;
        if (element < 0 || element > 5) {
            element = battle_members[source]->element_100;
        }
        if (item->physical_1F != 0) {
            stat = defender->defense_98;
        } else {
            stat = defender->magic_defense_96;
        }
        power = strength * 2 - stat;
        break;
    case 5:
        attack = &enemy_moves[(s16)(battle_command_records[source].resource_06 + 0x24)];
        element = attack->element_1C;
        if (element < 0 || element > 5) {
            element = attacker->profile_110->element_17;
        }
        if (attack->physical_1D != 0) {
            sum = attacker->attack_82;
            sum += attack->power_1A;
            power = sum * 2 - defender->defense_98;
        } else {
            sum = attacker->magic_94 * 2;
            power = sum - defender->magic_defense_96;
            power *= attack->power_1A;
            power /= 10;
        }
        break;
    case 6:
        break;
    }

    damage = battle_roll_scaled_amount((s16)power, (s16)element, attacker, defender);
    battle_command_records[target].hit_08 = 1;
    battle_slots[target].state_08 = 1;
    if (battle_members[target]->hp_14 <= damage) {
        battle_slots[target].state_08 = 5;
    }
    battle_piece_tasks[target]->result_24->damage_3C = damage;
    battle_piece_tasks[target]->result_24->value_44 = value;
}

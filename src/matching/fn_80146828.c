typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipCardEffectAccumulateDamageEffect {
    u8 pad_00[0x1C];
    s16 power_1C;
    s8 category_1E;
    s8 magic_1F;
    u8 pad_20[4];
} ShipCardEffectAccumulateDamageEffect;

typedef struct ShipCardEffectAccumulateDamageSpell {
    u8 pad_00[0x11];
    s8 category_11;
    u8 pad_12[0x18];
    s16 power_2A;
    u8 pad_2C[4];
} ShipCardEffectAccumulateDamageSpell;

typedef struct ShipCardEffectAccumulateDamageSkill {
    s16 power_00;
    u8 pad_02[7];
    s8 cost_09;
    u8 pad_0A[0x18];
} ShipCardEffectAccumulateDamageSkill;

typedef struct ShipCardEffectAccumulateDamageStats {
    u8 pad_00[0x1C];
    s16 defense_1C;
    u8 pad_1E[2];
    s16 spirit_20;
    u8 pad_22[0x22];
    s16 power_44;
    u8 pad_46[0x30];
    ShipCardEffectAccumulateDamageSkill skills_76[5];
} ShipCardEffectAccumulateDamageStats;

typedef struct ShipCardEffectAccumulateDamageMember {
    u8 pad_00[0x48];
    s16 attack_bonus_48;
    s16 magic_bonus_4A;
    s16 defense_bonus_4C;
    u8 pad_4E[0x2A];
} ShipCardEffectAccumulateDamageMember;

typedef struct ShipCardEffectAccumulateDamageArt {
    s16 power_00;
    u8 pad_02[8];
} ShipCardEffectAccumulateDamageArt;

typedef struct ShipCardEffectAccumulateDamageArts {
    u8 pad_00[0x32];
    ShipCardEffectAccumulateDamageArt arts_32[7];
    u8 pad_78[0x78 - 0x32 - 7 * 10];
} ShipCardEffectAccumulateDamageArts;

typedef struct ShipCardEffectAccumulateDamageSlot {
    s16 kind_00;
    u8 pad_02[0xF];
    s8 element_11;
    u8 pad_12[0xE];
    s16 points_20;
    u8 pad_22[7];
    s8 element_29;
    u8 pad_2A[0x14];
} ShipCardEffectAccumulateDamageSlot;

typedef struct ShipCardEffectAccumulateDamageBattle {
    u8 pad_00[0x20];
    ShipCardEffectAccumulateDamageStats *stats_20;
    ShipCardEffectAccumulateDamageStats *stats_24;
    u8 pad_28;
    u8 flags_29;
    u8 flags_2A;
    u8 pad_2B;
    ShipCardEffectAccumulateDamageSlot slots_2C[1];
} ShipCardEffectAccumulateDamageBattle;

extern ShipCardEffectAccumulateDamageBattle *ship_battle_table;
extern ShipCardEffectAccumulateDamageSpell magic_records[];
extern ShipCardEffectAccumulateDamageEffect item_records[];
extern ShipCardEffectAccumulateDamageArts ship_templates[];
extern ShipCardEffectAccumulateDamageEffect ship_item_records[];
extern ShipCardEffectAccumulateDamageEffect crew_records[];
extern ShipCardEffectAccumulateDamageMember party_derived_stats[];

extern u8 *ship_party_record(void);
extern s32 ship_card_damage_roll(s32 first, s32 second, s32 category, s32 index, s8 *selector);

void ship_card_effect_accumulate_damage(s8 *selector, s32 index)
{
    ShipCardEffectAccumulateDamageStats *self;
    ShipCardEffectAccumulateDamageStats *other;
    s8 side;
    s32 element;
    s32 power;
    s32 defense;
    s32 category;
    s32 id;

    /* Other categories leave power, defense and category unassigned; see
       */
    ship_party_record();
    side = selector[1];
    if (side == 0) {
        self = ship_battle_table->stats_20;
        other = ship_battle_table->stats_24;
        element = ship_battle_table->slots_2C[index].element_29;
    } else {
        self = ship_battle_table->stats_24;
        other = ship_battle_table->stats_20;
        element = ship_battle_table->slots_2C[index].element_11;
    }

    switch (selector[0]) {
    case 4:
        if (selector[7] == 0) {
            return;
        }
        if (selector[7] == 4) {
            return;
        }
        if (side == 0) {
            if (selector[4] == 1 &&
                ship_battle_table->slots_2C[index].points_20 <
                    self->skills_76[selector[5]].cost_09) {
                selector[7] = 4;
                return;
            }
            if (selector[4] != 2) {
                ship_battle_table->slots_2C[index].points_20 -=
                    self->skills_76[selector[5]].cost_09;
            }
            if (ship_battle_table->flags_2A & 2) {
                return;
            }
            power = self->skills_76[selector[5]].power_00;
            if (selector[4] != 1 && selector[4] != 2) {
                power += party_derived_stats[selector[3]].attack_bonus_48;
            }
            category = selector[6];
            defense = other->defense_1C;
        } else {
            if (ship_battle_table->flags_29 & 2) {
                return;
            }
            category = selector[6];
            power = ship_templates[selector[3]].arts_32[selector[5]].power_00;
            defense = other->defense_1C;
            defense += party_derived_stats[element].defense_bonus_4C;
        }
        if (selector[7] == 2) {
            defense = 0;
        }
        break;
    case 5:
        if (selector[7] == 0) {
            return;
        }
        if (selector[7] == 4) {
            return;
        }
        if (side == 0) {
            defense = other->spirit_20;
            category = magic_records[*(s16 *)(selector + 8)].category_11;
            power = magic_records[*(s16 *)(selector + 8)].power_2A;
            power += party_derived_stats[selector[3]].magic_bonus_4A;
        } else {
            power = magic_records[*(s16 *)(selector + 8)].power_2A;
            power += self->power_44;
            category = magic_records[*(s16 *)(selector + 8)].category_11;
            defense = other->spirit_20;
            defense += party_derived_stats[element].defense_bonus_4C;
        }
        break;
    case 1:
        if (selector[7] == 4) {
            return;
        }
        id = *(s16 *)(selector + 8) - 0x1E0;
        power = ship_item_records[id].power_1C;
        category = ship_item_records[id].category_1E;
        if (ship_item_records[id].magic_1F != 0) {
            defense = other->spirit_20;
        } else {
            defense = other->defense_1C;
        }
        break;
    case 7:
        id = *(s16 *)(selector + 8);
        power = crew_records[id].power_1C;
        category = crew_records[id].category_1E;
        if (crew_records[id].magic_1F != 0) {
            defense = other->spirit_20;
        } else {
            defense = other->defense_1C;
        }
        break;
    case 2:
        if (selector[7] == 4) {
            return;
        }
        id = *(s16 *)(selector + 8) - 0xF0;
        power = item_records[id].power_1C;
        category = item_records[id].category_1E;
        if (item_records[id].magic_1F != 0) {
            defense = other->spirit_20;
        } else {
            defense = other->defense_1C;
        }
        break;
    }

    *(s32 *)(selector + 0xC) += ship_card_damage_roll(power, defense, category, index, selector) * 10;
}

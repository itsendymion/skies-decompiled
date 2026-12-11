typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipAiEvaluateRuleRule {
    s16 kind_00;
    s16 value_02;
    s16 pass_04[4];
    s16 fail_0C[4];
} ShipAiEvaluateRuleRule;

typedef struct ShipAiEvaluateRuleCard {
    u8 pad_00[0x0E];
    s8 kind_0E;
    u8 pad_0F[4];
    s8 state_13;
    u8 pad_14[2];
    s8 target_16;
    u8 pad_17[0x0B];
    s16 id_22;
    u8 pad_24[2];
    s8 kind_26;
    u8 pad_27[0x17];
} ShipAiEvaluateRuleCard;

typedef struct ShipAiEvaluateRuleTable {
    u8 pad_00[0x28];
    s8 count_28;
    u8 pad_29[3];
    ShipAiEvaluateRuleCard cards_2C[1];
} ShipAiEvaluateRuleTable;

typedef struct ShipAiEvaluateRuleMember {
    u8 pad_00[0x14];
    s32 max_14;
    s32 current_18;
} ShipAiEvaluateRuleMember;

typedef struct ShipAiEvaluateRuleParty {
    u8 pad_00[0x20];
    ShipAiEvaluateRuleMember *first_20;
    ShipAiEvaluateRuleMember *second_24;
} ShipAiEvaluateRuleParty;

typedef struct ShipAiEvaluateRuleStats {
    u8 pad_00[8];
    s16 level_08;
} ShipAiEvaluateRuleStats;

extern void *ship_ai_rules;
extern ShipAiEvaluateRuleTable *ship_battle_table;

extern ShipAiEvaluateRuleStats *ship_party_record(void);
extern s32 game_rand(void);

static inline s32 element_kind(s32 value)
{
    s32 kind;

    switch (value) {
    case 0:
        kind = 4;
        break;
    case 1:
        kind = 5;
        break;
    case 2:
        kind = 6;
        break;
    case 3:
        kind = 3;
        break;
    default:
        kind = -1;
        break;
    }
    return kind;
}

s16 *ship_ai_evaluate_rule(s32 slot, s32 target)
{
    ShipAiEvaluateRuleRule (*rules)[4];
    ShipAiEvaluateRuleRule *rule;
    ShipAiEvaluateRuleTable *table;
    ShipAiEvaluateRuleMember *member;
    s32 matched;
    s32 value;
    s32 kind;
    s32 count;
    s32 i;
    s32 random;

    matched = 0;
    rules = ship_ai_rules;
    rule = &rules[slot][target];
    for (i = 0; i <= slot; i++) {
        if (rules[0][0].kind_00 == -2) {
            rule = &rules[0][target];
            break;
        }
    }
    value = rule->value_02;
    switch (rule->kind_00) {
    case -1:
        matched = 1;
        break;
    case 0:
        member = ((ShipAiEvaluateRuleParty *)ship_battle_table)->first_20;
        if (member->current_18 * 100 / member->max_14 <= value) {
            matched = 1;
        }
        break;
    case 1:
        member = ((ShipAiEvaluateRuleParty *)ship_battle_table)->second_24;
        if (member->current_18 * 100 / member->max_14 <= value) {
            matched = 1;
        }
        break;
    case 2:
        if (ship_party_record()->level_08 <= value) {
            matched = 1;
        }
        break;
    case 3:
        random = game_rand();
        if (random % 100 <= value) {
            matched = 1;
        }
        break;
    case 4:
        kind = element_kind(value);
        if (target != 0 && ship_battle_table->cards_2C[target - 1].kind_26 == kind) {
            matched = 1;
        }
        break;
    case 5:
        kind = element_kind(value);
        if ((s8)ship_battle_table->cards_2C[target].kind_0E == kind) {
            matched = 1;
        }
        break;
    case 6:
        table = ship_battle_table;
        count = table->count_28;
        for (i = 0; i < count; i++) {
            if (table->cards_2C[i].id_22 == 0x68) {
                matched = 1;
                break;
            }
        }
        break;
    case 7:
        table = ship_battle_table;
        count = table->count_28;
        for (i = 0; i < count; i++) {
            if (table->cards_2C[i].state_13 == 3) {
                matched = 1;
                break;
            }
        }
        break;
    case 8:
        i = count = 0;
        table = ship_battle_table;
        for (; i <= target; i++) {
            if (table->cards_2C[i].id_22 == 0x6B) {
                if (table->cards_2C[i].kind_0E == 4) {
                    switch (table->cards_2C[i].state_13) {
                    case 0:
                    case 3:
                        if (i == target) {
                            count++;
                        }
                        continue;
                    case 1:
                        if (table->cards_2C[i].target_16 >= target) {
                            count++;
                        }
                        continue;
                    case 2:
                        if (table->cards_2C[i].target_16 == target) {
                            count++;
                        }
                        continue;
                    default:
                        continue;
                    }
                }
                if (i == target) {
                    count++;
                }
            }
        }
        if (count >= 3) {
            matched = 1;
        }
        break;
    case 9:
        table = ship_battle_table;
        if (table->cards_2C[target].state_13 == 3) {
            matched = 1;
            break;
        }
        i = count = 0;
        for (; i <= target; i++) {
            if (table->cards_2C[i].id_22 == 0x6B) {
                if (table->cards_2C[i].kind_0E == 4) {
                    switch (table->cards_2C[i].state_13) {
                    case 0:
                    case 3:
                        if (i == target) {
                            count++;
                        }
                        continue;
                    case 1:
                        if (table->cards_2C[i].target_16 >= target) {
                            count++;
                        }
                        continue;
                    case 2:
                        if (table->cards_2C[i].target_16 == target) {
                            count++;
                        }
                        continue;
                    default:
                        continue;
                    }
                }
                if (i == target) {
                    count++;
                }
            }
        }
        if (count >= 2) {
            matched = 1;
        }
        break;
    }
    if (matched == 1) {
        return rule->pass_04;
    }
    return rule->fail_0C;
}

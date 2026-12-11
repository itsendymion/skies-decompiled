typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s16 state_00;
    s16 timer_02;
    u32 flags_04;
    s32 amount_08;
} BattleEffectHealPartyElseDamageInput;

typedef struct {
    u32 identifier_00;
    u32 owner_04;
    u32 state_08;
    u32 mode_0C;
    u32 flags_10;
    s32 value_14;
    s32 limit_18;
} BattleEffectHealPartyElseDamageRecord;

extern BattleEffectHealPartyElseDamageRecord *battle_members[];
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_effect_damage_member(BattleEffectHealPartyElseDamageInput *input, s16 index);

void battle_effect_heal_party_else_damage(BattleEffectHealPartyElseDamageInput *input, s16 index) {
    if (index < 4) {
        s32 value;
        BattleEffectHealPartyElseDamageRecord *record;
        s32 limit;

        record = battle_members[index];
        value = record->value_14;
        value += input->amount_08;
        limit = record->limit_18;
        if (limit < value) {
            value = limit;
        }
        record->value_14 = value;
        battle_slot_update_low_value_flag(index);
        input->timer_02 = 30;
    } else {
        battle_effect_damage_member(input, index);
    }
}

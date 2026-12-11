typedef struct {
    char pad[0x8];
    int value_delta;
} BattleEffectHandlerKind4849State;

typedef struct {
    char pad[0xfe];
    signed char value;
    signed char max_value;
} BattleEffectHandlerKind4849Record;

extern BattleEffectHandlerKind4849Record* battle_members[];

/*
 * Effect handler for kinds 48/49 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped add of the amount to s8 +0xFE
 * (max +0xFF).
 */
void battle_effect_handler_kind_48_49(BattleEffectHandlerKind4849State* state, short index) {
    BattleEffectHandlerKind4849Record* record;
    int delta;
    short value;
    signed char max_value;

    delta = state->value_delta;
    record = battle_members[index];
    value = record->value;
    max_value = record->max_value;
    value += delta;

    if (max_value < value) {
        value = max_value;
    }
    record->value = value;
}

typedef struct {
    char pad0[0x8];
    int value_delta;
    int byte_delta;
} BattleEffectHandlerKind5051State;

typedef struct {
    char pad0[0x14];
    int value;
    int max_value;
    char pad1[0xe2];
    signed char byte_value;
    signed char max_byte_value;
} BattleEffectHandlerKind5051Record;

extern BattleEffectHandlerKind5051Record* battle_members[];

extern void battle_slot_update_low_value_flag(short index);

/*
 * Effect handler for kinds 50/51 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Capped adds: `other` to s8 +0xFE
 * (max +0xFF) and the amount to +0x14 (max +0x18), then battle_slot_update_low_value_flag.
 */
void battle_effect_handler_kind_50_51(BattleEffectHandlerKind5051State* state, short index) {
    BattleEffectHandlerKind5051Record* record;
    short byte_value;
    signed char max_byte_value;
    int max_value;
    int value;

    record = battle_members[index];
    byte_value = record->byte_value;
    max_byte_value = record->max_byte_value;
    byte_value += state->byte_delta;

    if (max_byte_value < byte_value) {
        byte_value = max_byte_value;
    }
    record->byte_value = byte_value;

    record = battle_members[index];
    value = record->value;
    max_value = record->max_value;
    value += state->value_delta;

    if (max_value < value) {
        value = max_value;
    }
    record->value = value;
    battle_slot_update_low_value_flag(index);
}

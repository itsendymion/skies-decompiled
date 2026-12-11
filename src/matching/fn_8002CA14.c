typedef struct {
    char pad0[0x8];
    short value;
    short delta;
    char pad1[0x2];
    short flags;
} BattleEffectHandlerKind36Obj;

extern BattleEffectHandlerKind36Obj* battle_members[];

/*
 * Effect handler for kind 36 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Grows +0xA by 10 and adds it to +0x8.
 */
void battle_effect_handler_kind_36(void* unused, short index) {
    BattleEffectHandlerKind36Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x400;
    obj->delta += 10;
    obj->value += obj->delta;
}

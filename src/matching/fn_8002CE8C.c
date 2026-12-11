typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x84];
    short base_x;
    char pad2[0xa];
    short value_x;
    char pad3[0x50];
    short delta_x;
} BattleEffectHandlerKind23Obj;

extern BattleEffectHandlerKind23Obj* battle_members[];

/*
 * Effect handler for kind 23 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Quarter penalty on element 0 of the
 * six-entry stats (modifier +0xA0, derived +0x94).
 */
void battle_effect_handler_kind_23(void* unused, short index) {
    BattleEffectHandlerKind23Obj* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x20;
    delta = obj->delta_x / 4;
    obj->value_x -= delta;
    obj->base_x += obj->value_x;
}

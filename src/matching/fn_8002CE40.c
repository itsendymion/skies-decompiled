typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x86];
    short base_y;
    char pad2[0xa];
    short value_y;
    char pad3[0x50];
    short delta_y;
} BattleEffectHandlerKind24Obj;

extern BattleEffectHandlerKind24Obj* battle_members[];

/*
 * Effect handler for kind 24 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Quarter penalty on element 1 of the
 * six-entry stats (modifier +0xA2, derived +0x96).
 */
void battle_effect_handler_kind_24(void* unused, short index) {
    BattleEffectHandlerKind24Obj* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x40;
    delta = obj->delta_y / 4;
    obj->value_y -= delta;
    obj->base_y += obj->value_y;
}

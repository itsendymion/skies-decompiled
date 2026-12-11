typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x86];
    short base_y;
    char pad2[0xa];
    short value_y;
    char pad3[0x50];
    short delta_y;
} BattleEffectHandlerKind19Obj;

extern BattleEffectHandlerKind19Obj* battle_members[];

/*
 * Effect handler for kind 19 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Adds base/4 to modifier +0xA2 (element 1)
 * and adds the modifier to derived +0x96.
 */
void battle_effect_handler_kind_19(void* unused, short index) {
    BattleEffectHandlerKind19Obj* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x2;
    delta = obj->delta_y / 4;
    obj->value_y += delta;
    obj->base_y += obj->value_y;
}

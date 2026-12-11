typedef struct {
    char pad0[0x8];
    short value;
    short delta;
    char pad1[0x2];
    short flags;
} BattleEffectHandlerKind37Obj;

extern BattleEffectHandlerKind37Obj* battle_members[];

/*
 * Effect handler for kind 37 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Sets +0x8 to 100 and stores the
 * change in +0xA.
 */
void battle_effect_handler_kind_37(void* unused, short index) {
    BattleEffectHandlerKind37Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x800;
    obj->delta = 100 - obj->value;
    obj->value = 100;
}

typedef struct {
    char pad0[0x1c];
    unsigned int flags;
} BattleEffectHandlerKind910Obj;

extern BattleEffectHandlerKind910Obj* battle_members[];

/*
 * Effect handler for kinds 9/10 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Sets status bit 0x400 and clears bits
 * 0x1 and 0x1000 in +0x1C.
 */
void battle_effect_handler_kind_9_10(void* unused, short index) {
    BattleEffectHandlerKind910Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x400;
    obj->flags &= ~1u;
    obj->flags &= ~0x1000u;
}

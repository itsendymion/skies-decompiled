typedef struct {
    short field_0;
    short field_2;
    char pad4[0xa];
    short flags;
    char pad10[0xc];
    unsigned int flags2;
} BattleEffectHandlerKind11Obj;

extern BattleEffectHandlerKind11Obj* battle_members[];

/*
 * Effect handler for kind 11 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Clears transient state, sets status bit
 * 0x800 and clears bit 0x1.
 */
void battle_effect_handler_kind_11(void* unused, short index) {
    BattleEffectHandlerKind11Obj* obj;
    unsigned int flags2;

    (void)unused;

    obj = battle_members[index];
    obj->flags2 &= ~0x400u;
    flags2 = obj->flags2;
    if (flags2 & 0x01000000u) {
        obj->flags2 = flags2 & ~0x01000000u;
        obj->flags2 &= ~0x00040000u;
        obj->flags &= ~0x200;
        obj->field_2 = 0;
        obj->field_0 = 0;
    }
    obj->flags2 |= 0x800;
    obj->flags2 &= ~1u;
}

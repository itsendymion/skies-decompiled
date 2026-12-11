typedef struct {
    short field_0;
    short field_2;
    char pad4[0xa];
    short flags;
    char pad10[0xc];
    unsigned int flags2;
} BattleEffectHandlerKind3Obj;

extern BattleEffectHandlerKind3Obj* battle_members[];

/*
 * Effect handler for kind 3 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Sets status bit 0x80 and clears transient
 * state. The ungated form of kind 4.
 */
void battle_effect_handler_kind_3(void* unused, short index) {
    BattleEffectHandlerKind3Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags2 |= 0x80;
    obj->flags &= ~0x200;
    obj->flags2 &= ~0x00040000u;
    obj->field_2 = 0;
    obj->field_0 = 0;
    obj->flags2 &= ~0x400u;
}

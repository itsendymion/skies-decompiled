typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0xc];
    int flags2;
    char pad2[0x68];
    short base_y;
    char pad3[0x8];
    short value_y;
    char pad4[0x5c];
    short delta_y;
} BattleEffectHandlerKind20Obj;

extern BattleEffectHandlerKind20Obj* battle_members[];

/*
 * Effect handler for kind 20 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Sets modifier +0x92 to base +0xF0 / 2
 * (flag 0x200000) and adds it to derived +0x88.
 */
void battle_effect_handler_kind_20(void* unused, short index) {
    BattleEffectHandlerKind20Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x4;
    obj->flags2 |= 0x200000;
    obj->value_y = obj->delta_y / 2;
    obj->base_y += obj->value_y;
}

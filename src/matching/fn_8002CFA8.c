typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0xc];
    int flags2;
    char pad2[0x74];
    short base_x;
    short base_y;
    char pad3[0x8];
    short value_x;
    short value_y;
    char pad4[0x4e];
    short delta_x;
    short delta_y;
} BattleEffectHandlerKind21Obj;

extern BattleEffectHandlerKind21Obj* battle_members[];

/*
 * Effect handler for kind 21 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Sets the +0xA0/+0xA2 modifiers to base/4
 * (flag 0x100000) and adds them to derived +0x94/+0x96.
 */
void battle_effect_handler_kind_21(void* unused, short index) {
    BattleEffectHandlerKind21Obj* obj;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x8;
    obj->flags2 |= 0x100000;
    obj->value_x = obj->delta_x / 4;
    obj->base_x += obj->value_x;
    obj->value_y = obj->delta_y / 4;
    obj->base_y += obj->value_y;
}

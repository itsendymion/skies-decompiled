typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x78];
    short base_z;
    char pad2[0x8];
    short value_z;
    char pad3[0x5c];
    short delta_z;
} BattleEffectHandlerKind25Obj;

extern BattleEffectHandlerKind25Obj* battle_members[];

/*
 * Effect handler for kind 25 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Halves element 4 of the five-entry
 * stats (modifier +0x92 -= base/2), then adds it to derived +0x88.
 */
void battle_effect_handler_kind_25(void* unused, short index) {
    BattleEffectHandlerKind25Obj* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x80;
    delta = obj->delta_z / 2;
    obj->value_z -= delta;
    obj->base_z += obj->value_z;
}

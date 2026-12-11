typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x90];
    short base_x;
    short base_y;
    short base_z;
    short base_rx;
    short base_ry;
    short base_rz;
    char pad2[0x46];
    short delta_x;
    short delta_y;
    short delta_z;
    short delta_rx;
    short delta_ry;
    short delta_rz;
} BattleEffectHandlerKind22Obj;

extern BattleEffectHandlerKind22Obj* battle_members[];
extern void battle_record_recompute_derived_stats(BattleEffectHandlerKind22Obj* obj);

/*
 * Effect handler for kind 22 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Adds base/4 to all six +0xA0 modifiers
 * and recomputes the derived stats.
 */
void battle_effect_handler_kind_22(void* unused, short index) {
    BattleEffectHandlerKind22Obj** table;
    BattleEffectHandlerKind22Obj* obj;

    (void)unused;

    table = battle_members;
    obj = table[index];
    obj->flags |= 0x10;
    obj->base_x += obj->delta_x / 4;
    obj->base_y += obj->delta_y / 4;
    obj->base_z += obj->delta_z / 4;
    obj->base_rx += obj->delta_rx / 4;
    obj->base_ry += obj->delta_ry / 4;
    obj->base_rz += obj->delta_rz / 4;
    battle_record_recompute_derived_stats(obj);
}

typedef struct {
    char pad0[0x46];
    short field_46;
} BattleEffectHandlerKind8ObjInner;

typedef struct {
    char pad0[0x24];
    BattleEffectHandlerKind8ObjInner* inner;
} BattleEffectHandlerKind8ObjOuter;

typedef struct {
    short field_0;
    short field_2;
    char field_4;
    char pad5[9];
    short field_e;
    char pad10[0xc];
    unsigned int flags;
} BattleEffectHandlerKind8Obj;

extern BattleEffectHandlerKind8ObjOuter* battle_piece_tasks[];
extern BattleEffectHandlerKind8Obj* battle_members[];
extern void battle_record_zero_modifiers(BattleEffectHandlerKind8Obj* obj);
extern void battle_effect_damage_member(void* arg0, short index);

/*
 * Effect handler for kind 8 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). When the gate is open, enters status state 3
 * (the kind-7 body), then always applies the kind-0 effect.
 */
void battle_effect_handler_kind_8(void* arg0, short index) {
    BattleEffectHandlerKind8ObjInner* inner;
    BattleEffectHandlerKind8Obj* obj;

    inner = battle_piece_tasks[index]->inner;
    /* Gate: halfword +0x46 of the slot's sub-object is not -1. */
    if (inner->field_46 != -1) {
        obj = battle_members[index];
        if (obj->flags & 0x800u) {
            obj->flags |= 0x02000000u;
        }
        obj->field_e = 0;
        obj->flags &= 8u;
        obj->flags |= 0x4000u;
        obj->field_4 = 3;
        obj->field_2 = 0;
        obj->field_0 = 0;
        battle_record_zero_modifiers(obj);
    }
    battle_effect_damage_member(arg0, index);
}

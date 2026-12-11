typedef struct {
    char pad0[0x46];
    short field_46;
} BattleEffectHandlerKind6ObjInner;

typedef struct {
    char pad0[0x24];
    BattleEffectHandlerKind6ObjInner* inner;
} BattleEffectHandlerKind6ObjOuter;

typedef struct {
    char pad0[0x14];
    int field_14;
} BattleEffectHandlerKind6Obj;

extern BattleEffectHandlerKind6ObjOuter* battle_piece_tasks[];
extern BattleEffectHandlerKind6Obj* battle_members[];

extern void battle_member_retire_defeated(short index);
extern void battle_effect_damage_member(void* arg0, short index);

/*
 * Effect handler for kind 6 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Gate open: zero +0x14 and run battle_member_retire_defeated;
 * otherwise apply the kind-0 effect (battle_effect_damage_member).
 */
void battle_effect_handler_kind_6(void* arg0, short index) {
    BattleEffectHandlerKind6ObjInner* inner;
    BattleEffectHandlerKind6Obj* obj;

    inner = battle_piece_tasks[index]->inner;
    if (inner->field_46 != -1) {
        obj = battle_members[index];
        obj->field_14 = 0;
        battle_member_retire_defeated(index);
    } else {
        battle_effect_damage_member(arg0, index);
    }
}

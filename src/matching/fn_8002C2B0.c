typedef struct {
    short value;
    short target_value;
    char pad0[0xa];
    short flags;
    char pad1[0xc];
    unsigned int flags2;
} BattleEffectHandlerKind72Obj;

typedef struct {
    char pad0[0x24];
    void* sub;
} BattleEffectHandlerKind72ObjEntry;

typedef struct {
    char pad0[0x46];
    short timer;
} BattleEffectHandlerKind72ObjSub;

extern BattleEffectHandlerKind72ObjEntry* battle_piece_tasks[];
extern BattleEffectHandlerKind72Obj* battle_members[];

extern void battle_effect_damage_member(void* unused, short index);

/*
 * Effect handler for kind 72 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Applies the kind-0 effect, then, when the
 * slot gate is open (+0x46 != -1), clears transient state and sets bit 0x1000.
 */
void battle_effect_handler_kind_72(void* unused, short index) {
    BattleEffectHandlerKind72Obj* obj;
    unsigned int flags2;
    int offset;

    offset = index * 4;
    obj = *(BattleEffectHandlerKind72Obj**)((char*)battle_members + offset);
    battle_effect_damage_member(unused, index);

    if (((BattleEffectHandlerKind72ObjSub*)(*(BattleEffectHandlerKind72ObjEntry**)((char*)battle_piece_tasks + offset))->sub)->timer != -1) {
        /* Same body as kind 14 (battle_effect_handler_kind_14). */
        obj->flags2 &= ~0x400u;

        flags2 = obj->flags2;
        if (flags2 & 0x01000000u) {
            obj->flags2 = flags2 & ~0x01000000u;
            obj->flags &= ~0x200;
            obj->flags2 &= ~0x00040000u;
            obj->target_value = 0;
            obj->value = 0;
        }

        obj->flags2 |= 0x1000;
    }
}

typedef struct {
    short value;
    short target_value;
    char pad0[0xa];
    short flags;
    char pad1[0xc];
    unsigned int flags2;
} BattleEffectKind0ThenFlagResetObj;

typedef struct {
    char pad0[0x24];
    void* sub;
} BattleEffectKind0ThenFlagResetObjEntry;

typedef struct {
    char pad0[0x46];
    short timer;
} BattleEffectKind0ThenFlagResetObjSub;

extern BattleEffectKind0ThenFlagResetObjEntry* battle_piece_tasks[];
extern BattleEffectKind0ThenFlagResetObj* battle_members[];

extern void battle_effect_damage_member(void* unused, short index);

void battle_effect_kind0_then_flag_reset(void* unused, short index) {
    BattleEffectKind0ThenFlagResetObj* obj;
    unsigned int flags2;
    int offset;

    offset = index * 4;
    obj = *(BattleEffectKind0ThenFlagResetObj**)((char*)battle_members + offset);
    battle_effect_damage_member(unused, index);

    if (((BattleEffectKind0ThenFlagResetObjSub*)(*(BattleEffectKind0ThenFlagResetObjEntry**)((char*)battle_piece_tasks + offset))->sub)->timer != -1) {
        obj->flags2 &= ~0x400u;

        flags2 = obj->flags2;
        if (flags2 & 0x01000000u) {
            obj->flags2 = flags2 & ~0x01000000u;
            obj->flags &= ~0x200;
            obj->flags2 &= ~0x00040000u;
            obj->target_value = 0;
            obj->value = 0;
        }

        obj->flags2 |= 0x800;
        obj->flags2 &= ~1u;
    }
}

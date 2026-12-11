typedef struct {
    short value;
    short target_value;
    char pad0[0xa];
    short flags;
    char pad1[0xc];
    unsigned int flags2;
} BattleEffectSetStatus40000HeldObj;

typedef struct {
    char pad0[0x24];
    void* sub;
} BattleEffectSetStatus40000HeldObjEntry;

typedef struct {
    char pad0[0x3c];
    int target_value;
} BattleEffectSetStatus40000HeldObjSub;

extern BattleEffectSetStatus40000HeldObjEntry* battle_piece_tasks[];
extern BattleEffectSetStatus40000HeldObj* battle_members[];

void battle_effect_set_status_40000_held(void* unused, short index) {
    BattleEffectSetStatus40000HeldObj* obj;
    BattleEffectSetStatus40000HeldObjSub* sub;

    (void)unused;

    obj = battle_members[index];
    obj->flags2 |= 0x01000000u;
    obj->flags2 |= 0x400;
    obj->flags2 |= 0x00040000u;
    obj->flags |= 0x200;
    sub = battle_piece_tasks[index]->sub;
    obj->target_value = sub->target_value;
    obj->value = obj->target_value;
}

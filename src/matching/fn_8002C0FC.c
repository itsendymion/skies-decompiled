typedef struct {
    char pad0[0x46];
    short field_46;
} Fn8002C0FCInner;

typedef struct {
    char pad0[0x24];
    Fn8002C0FCInner* inner;
} Fn8002C0FCOuter;

typedef struct {
    short field_0;
    short field_2;
    char pad4[0xa];
    short flags;
    char pad10[0xc];
    unsigned int flags2;
} Fn8002C0FCObject;

extern Fn8002C0FCOuter* battle_piece_tasks[];
extern Fn8002C0FCObject* battle_members[];
extern void battle_effect_damage_member(void* arg0, short index);

void battle_effect_damage_and_clear_status_40000(void* arg0, short index) {
    Fn8002C0FCInner* inner;
    Fn8002C0FCObject* obj;

    inner = battle_piece_tasks[index]->inner;
    obj = battle_members[index];
    if (inner->field_46 != -1) {
        obj->flags2 |= 0x80;
        obj->flags &= ~0x200;
        obj->flags2 &= ~0x00040000u;
        obj->field_2 = 0;
        obj->field_0 = 0;
        obj->flags2 &= ~0x400u;
    }
    battle_effect_damage_member(arg0, index);
}

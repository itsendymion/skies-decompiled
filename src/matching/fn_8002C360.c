typedef struct {
    short value;
    short target_value;
    char pad0[0xa];
    short flags;
    char pad1[0xc];
    unsigned int flags2;
} Obj8002C360;

typedef struct {
    char pad0[0x24];
    void* sub;
} Obj8002C360Entry;

typedef struct {
    char pad0[0x46];
    short timer;
} Obj8002C360Sub;

extern Obj8002C360Entry* battle_piece_tasks[];
extern Obj8002C360* battle_members[];

extern void battle_effect_damage_member(void* unused, short index);

void battle_effect_kind0_then_flag_reset(void* unused, short index) {
    Obj8002C360* obj;
    unsigned int flags2;
    int offset;

    offset = index * 4;
    obj = *(Obj8002C360**)((char*)battle_members + offset);
    battle_effect_damage_member(unused, index);

    if (((Obj8002C360Sub*)(*(Obj8002C360Entry**)((char*)battle_piece_tasks + offset))->sub)->timer != -1) {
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

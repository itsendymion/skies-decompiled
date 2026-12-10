typedef struct {
    short value;
    short target_value;
    char pad0[0xa];
    short flags;
    char pad1[0xc];
    unsigned int flags2;
} Obj8002C1A8;

typedef struct {
    char pad0[0x24];
    void* sub;
} Obj8002C1A8Entry;

typedef struct {
    char pad0[0x3c];
    int target_value;
} Obj8002C1A8Sub;

extern Obj8002C1A8Entry* battle_piece_tasks[];
extern Obj8002C1A8* battle_members[];

void battle_effect_set_status_40000_held(void* unused, short index) {
    Obj8002C1A8* obj;
    Obj8002C1A8Sub* sub;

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

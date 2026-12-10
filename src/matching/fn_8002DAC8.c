typedef struct {
    char pad0[0x46];
    short field_46;
} Obj8002DAC8Inner;

typedef struct {
    char pad0[0x24];
    Obj8002DAC8Inner* inner;
} Obj8002DAC8Outer;

typedef struct {
    short field_0;
    short field_2;
    char pad4[0xa];
    short flags;
    char pad10[0xc];
    unsigned int flags2;
} Obj8002DAC8;

extern Obj8002DAC8Outer* battle_piece_tasks[];
extern Obj8002DAC8* battle_members[];
extern void battle_effect_damage_member(void* arg0, short index);

/*
 * Effect handler for kind 4 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). When the gate is open, sets status bit 0x80
 * and clears transient state (kind-3 body), then applies the kind-0 effect.
 */
void battle_effect_handler_kind_4(void* arg0, short index) {
    Obj8002DAC8Inner* inner;
    Obj8002DAC8* obj;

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

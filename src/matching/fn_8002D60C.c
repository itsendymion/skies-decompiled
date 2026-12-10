typedef struct {
    short field_0;
    short field_2;
    char field_4;
    char pad5[9];
    short field_e;
    char pad10[0xc];
    unsigned int flags;
} Obj8002D60C;

extern Obj8002D60C* battle_members[];
extern void battle_record_zero_modifiers(Obj8002D60C* obj);

/*
 * Effect handler for kind 7 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Enters status state 3: keeps only flag bit 3,
 * sets 0x4000 and byte +0x4 = 3, and resets the stat modifiers.
 */
void battle_effect_handler_kind_7(void* unused, short index) {
    Obj8002D60C* obj;
    unsigned int flags;

    (void)unused;

    obj = battle_members[index];
    flags = obj->flags;
    if (flags & 0x800u) {
        obj->flags = flags | 0x02000000u;
    }
    obj->field_e = 0;
    obj->flags &= 8u;
    obj->flags |= 0x4000u;
    obj->field_4 = 3;
    obj->field_2 = 0;
    obj->field_0 = 0;
    battle_record_zero_modifiers(obj);
}

typedef struct {
    char pad0[0xe];
    short flags;
    char pad1[0x84];
    short base_y;
    char pad2[0xa];
    short value_y;
    char pad3[0x50];
    short delta_y;
} Obj8002D0B8;

extern Obj8002D0B8* battle_members[];

/*
 * Effect handler for kind 18 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Adds base/4 to modifier +0xA0 (element 0)
 * and adds the modifier to derived +0x94.
 */
void battle_effect_handler_kind_18(void* unused, short index) {
    Obj8002D0B8* obj;
    int delta;

    (void)unused;

    obj = battle_members[index];
    obj->flags |= 0x8;
    delta = obj->delta_y / 4;
    obj->value_y += delta;
    obj->base_y += obj->value_y;
}

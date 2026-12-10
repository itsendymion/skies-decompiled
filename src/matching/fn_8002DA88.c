typedef struct {
    char pad0[0x14];
    int field_14;
} Obj8002DA88;

extern Obj8002DA88* battle_members[];
extern void battle_member_retire_defeated(short index);

/*
 * Effect handler for kind 5 of battle_effect_handlers, called by
 * battle_effect_apply as handler(effect, target). Zeroes the record value +0x14 and runs
 * battle_member_retire_defeated.
 */
void battle_effect_handler_kind_5(void* unused, short index) {
    Obj8002DA88* obj;

    (void)unused;

    obj = battle_members[index];
    obj->field_14 = 0;
    battle_member_retire_defeated(index);
}

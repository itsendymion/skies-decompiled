extern int battle_actor_find_record(void* object, short mode, short value);

typedef struct IndexedStateRecord {
    short field_00;
    short field_02;
    short field_04;
    short value_06;
    int field_08;
    int field_0C;
    int field_10;
    int field_14;
} IndexedStateRecord;

int battle_character_action_motion_id(void* object, short mode, short lookup_value) {
    unsigned char* container = *(unsigned char**)((unsigned char*)object + 0x24);
    unsigned char* state = *(unsigned char**)(container + 0x4C);
    int index = battle_actor_find_record(container, mode, lookup_value);

    if (mode == 2 || mode == 7) {
        short selected = *(short*)(state + 0x204);
        if (selected != 0) {
            IndexedStateRecord* records = *(IndexedStateRecord**)(state + 0xDC);
            return records[selected].value_06;
        }
    }

    {
        IndexedStateRecord* records = *(IndexedStateRecord**)(state + 0xDC);
        return records[(short)index].value_06;
    }
}

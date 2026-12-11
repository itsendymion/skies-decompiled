typedef signed short s16;
typedef signed int s32;

typedef struct BattleLightRegistrySetValueSlot {
    void *field_00;
    void *field_04;
    void *field_08;
    unsigned char field_0C;
    char pad_0D[3];
} BattleLightRegistrySetValueSlot;

extern BattleLightRegistrySetValueSlot battle_light_registry[];

/* Stores a caller value in registry slot `index` (+0x08); ignores index >= 4. */
void battle_light_registry_set_value(s32 index, void *value) {
    s32 slot_index = (s16)index;

    if (slot_index >= 4) {
        return;
    }

    battle_light_registry[slot_index].field_08 = value;
}

typedef signed short s16;
typedef signed int s32;

typedef struct BattleLightRegistrySlotIsFreeSlot {
    void *field_00;
    void *field_04;
    void *field_08;
    unsigned char field_0C;
    char pad_0D[3];
} BattleLightRegistrySlotIsFreeSlot;

extern BattleLightRegistrySlotIsFreeSlot battle_light_registry[];

/* Returns 1 when registry slot `index` (< 4) of battle_light_registry is free, else 0. */
s32 battle_light_registry_slot_is_free(s32 index) {
    s32 slot_index = (s16)index;

    if (slot_index >= 4) {
        return 0;
    }

    return battle_light_registry[slot_index].field_0C == 0;
}

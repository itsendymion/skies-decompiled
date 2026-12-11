typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleDescriptorRegistrySlotInitSlot {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 field_0C;
    char pad_0D[3];
} BattleDescriptorRegistrySlotInitSlot;

extern BattleDescriptorRegistrySlotInitSlot battle_light_registry[];

void battle_descriptor_registry_slot_init(s32 index, void *field_00, void *field_04) {
    s32 slot_index = (s16)index;
    battle_light_registry[slot_index].field_00 = field_00;
    battle_light_registry[slot_index].field_04 = field_04;
    battle_light_registry[slot_index].field_08 = 0;
    battle_light_registry[slot_index].field_0C = 1;
}

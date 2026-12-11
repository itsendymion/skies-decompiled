typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

/* Registry slot: entry copy, descriptor, user value, in-use flag. */
typedef struct BattleDescriptorRegistryReleaseSlot {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 field_0C;
    char pad_0D[3];
} BattleDescriptorRegistryReleaseSlot;

extern BattleDescriptorRegistryReleaseSlot battle_light_registry[];

void *memset(void *dest, s32 value, unsigned long count);
void light_bank1_switch(s32 arg0, s32 arg1);

/* Frees the battle_light_registry registry slot whose descriptor is `target`. An entry
   of kind 4 first resets effect state (slot index + 1) to mode 0. Returns 0. */
s32 battle_descriptor_registry_release(void *target) {
    s32 index;
    void *entry;

    entry = 0;

    for (index = 0; index < 4; index++) {
        if (battle_light_registry[index].field_04 == target) {
            entry = battle_light_registry[index].field_00;
            break;
        }
    }

    if (entry == 0) {
        return 0;
    }

    /* Entry kind byte; +0x08 halfword is the entry's registry slot index. */
    switch (*(char *)entry) {
    case 4:
        light_bank1_switch(((s16 *)entry)[4] + 1, 0);
        break;
    }

    memset(&battle_light_registry[index], 0, sizeof(BattleDescriptorRegistryReleaseSlot));
    return 0;
}

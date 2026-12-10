typedef signed short s16;
typedef signed int s32;

/* Same 4 x 16-byte registry, viewed as four words per slot. */
extern void *battle_light_registry[][4];

/* Returns registry slot `index`'s entry pointer (word 0, the descriptor
   payload's entry copy), or null for index >= 4. */
void *battle_descriptor_registry_entry(s32 index) {
    s32 slot_index = (s16)index;
    void *(*slots)[4];

    if (slot_index >= 4) {
        return 0;
    }

    slots = battle_light_registry;
    return slots[slot_index][0];
}

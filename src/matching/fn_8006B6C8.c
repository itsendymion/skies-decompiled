typedef signed short s16;
typedef signed int s32;

typedef struct Fn8006B6C8Slot {
    void *field_00;
    void *field_04;
    void *field_08;
    unsigned char field_0C;
    char pad_0D[3];
} Fn8006B6C8Slot;

extern Fn8006B6C8Slot battle_light_registry[];

/* Returns registry slot `index`'s caller value (+0x08), or null for index >= 4. */
void *battle_light_registry_get_value(s32 index) {
    s32 slot_index = (s16)index;

    if (slot_index >= 4) {
        return 0;
    }

    return battle_light_registry[slot_index].field_08;
}

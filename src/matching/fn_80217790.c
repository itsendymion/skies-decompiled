typedef struct SubsystemEntry {
    void *handle_00;
    unsigned char pad_04[8];
    int active_0c;
    unsigned char pad_10[4];
} SubsystemEntry;

extern SubsystemEntry sound_effect_slots[6];
extern void fn_8026DB9C(void *handle);

void sound_slots_pause(void) {
    SubsystemEntry *entry = sound_effect_slots;
    int index;

    for (index = 0; index < 6; index++, entry++) {
        if (entry->handle_00 != (void *)-1) {
            fn_8026DB9C(entry->handle_00);
            entry->active_0c = 1;
        }
    }
}

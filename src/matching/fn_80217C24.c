typedef unsigned char u8;

typedef struct {
    void *handle_00;
    u8 pad_04[4];
    int timeout_08;
    u8 pad_0C[8];
} SoundSlotsStopCopyEntry;

extern SoundSlotsStopCopyEntry sound_effect_slots[6];
extern void *music_sequence_handle;

extern void fn_8026DBD4(void *handle);

void sound_slots_stop_copy(void)
{
    SoundSlotsStopCopyEntry *entry = sound_effect_slots;
    int index;

    for (index = 0; index < 6; index++, entry++) {
        if (entry->handle_00 != (void *)-1) {
            if (entry->handle_00 != music_sequence_handle) {
                fn_8026DBD4(entry->handle_00);
            }
            entry->handle_00 = (void *)-1;
            entry->timeout_08 = 10000;
        }
    }
}

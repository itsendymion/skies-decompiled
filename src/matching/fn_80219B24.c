typedef signed int s32;
typedef unsigned int u32;

typedef struct SoundTrackLoadCallbackBit0State {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    u32 word_10;
    u32 word_14;
    u32 word_18;
    u32 word_1C;
    u32 word_20;
    u32 word_24;
    u32 word_28;
    u32 word_2C;
    u32 word_30;
    u32 flags;
} SoundTrackLoadCallbackBit0State;

extern SoundTrackLoadCallbackBit0State *sound_track_loading;
extern void fn_8023A8E0(void *value);

void sound_track_load_callback_bit0(s32 enabled, void *value) {
    fn_8023A8E0(value);
    if (sound_track_loading != 0) {
        sound_track_loading->flags |= enabled > 0 ? 1 : 0x11;
    }
}

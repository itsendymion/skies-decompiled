typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct ChannelState {
    u8 pad_00[0x18];
    s16 current;
    s16 target;
    u8 pad_1C[0x40];
} ChannelState;

typedef struct RuntimeState {
    u8 pad_00[0x80];
    u32 channel_flags;
} RuntimeState;

extern ChannelState game_progress[];
extern RuntimeState event_flag_bits;

s32 script_cmd_party_restore_hp(u16 flags, ParserState *state) {
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u32 channel_flags;

        state->cursor += 4;
        channel_flags = event_flag_bits.channel_flags;
        if (((channel_flags >> 8) & 1) != 0) {
            game_progress[0].current = game_progress[0].target;
        }
        if ((channel_flags & 0x200) != 0) {
            game_progress[1].current = game_progress[1].target;
        }
        if ((channel_flags & 0x400) != 0) {
            game_progress[2].current = game_progress[2].target;
        }
        if ((channel_flags & 0x800) != 0) {
            game_progress[3].current = game_progress[3].target;
        }
        if ((channel_flags & 0x1000) != 0) {
            game_progress[4].current = game_progress[4].target;
        }
        if ((channel_flags & 0x2000) != 0) {
            game_progress[5].current = game_progress[5].target;
        }
    }
    return (s16)((masked_flags >> 3) & 1);
}

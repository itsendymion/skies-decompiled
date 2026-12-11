typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct AklzNextByteSyncState {
    char pad_00[0x58];
    s32 stream_offset;
    char pad_5C[4];
    s32 stream_end;
    s32 byte_index;
    char pad_68[4];
    u32 buffer_index;
    u8 *buffer;
} AklzNextByteSyncState;

extern void system_poll_reset_and_disc(s32 arg0);
extern s32 disc_error_message_for_status(void);
extern void disc_error_show_until_recovered(void);
extern s32 fn_8023AB88(void *stream, void *buffer, s32 size, s32 offset, s32 arg4, s32 arg5);
extern s32 fn_8023CD10(void *stream);

s32 aklz_next_byte_sync(AklzNextByteSyncState *state, u8 *out) {
    s32 size;
    s32 marker;

    if (state->byte_index >= state->stream_end) {
        return 0;
    }

    state->buffer_index &= ((u32)-1 >> 15);
    if (state->buffer_index == 0) {
        if (state->stream_offset + 0x20000 < state->stream_end) {
            size = 0x20000;
        } else {
            size = state->stream_end - state->stream_offset;
        }
        size = (size + 0x1F) & ~0x1F;
        fn_8023AB88(&state->pad_00[4], state->buffer, size, state->stream_offset, 0, 2);
        while (fn_8023CD10(&state->pad_00[4]) != 0) {
            system_poll_reset_and_disc(0);
            marker = disc_error_message_for_status();
            if (marker != -1) {
                disc_error_show_until_recovered();
            }
        }
        state->stream_offset += size;
    }

    *out = state->buffer[state->buffer_index++];
    state->byte_index++;
    return 1;
}

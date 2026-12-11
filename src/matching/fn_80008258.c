typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StreamFileLengthState {
    u8 pad0[0x34];
    u32 value34;
} StreamFileLengthState;

extern StreamFileLengthState* stream_file_info;

/* Reports the open stream file's length (DVDFileInfo +0x34) rounded up
   to 32 bytes. Always returns 1. */
s32 stream_file_length(u32* out_value) {
    *out_value = (stream_file_info->value34 + 0x1F) & ~0x1F;
    return 1;
}

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn80008258State {
    u8 pad0[0x34];
    u32 value34;
} Fn80008258State;

extern Fn80008258State* stream_file_info;

/* Reports the open stream file's length (DVDFileInfo +0x34) rounded up
   to 32 bytes. Always returns 1. */
s32 stream_file_length(u32* out_value) {
    *out_value = (stream_file_info->value34 + 0x1F) & ~0x1F;
    return 1;
}

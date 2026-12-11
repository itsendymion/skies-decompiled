typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct StreamFileOpenState {
    u8 pad0[0x34];
    u32 value34;
} StreamFileOpenState;

extern u8 stream_file_dvd_record[];
extern u8 stream_cache_storage[];
extern s32 texture_cache_error[];
extern s32 stream_file_size;
extern s32 stream_file_sector_count;
extern s32 stream_file_sector_offset;
extern s32 stream_file_state;
extern s32 stream_file_sector;
extern s32 stream_file_position;
extern s32 stream_cache_bytes;
extern s32 stream_cache_sector_count;
extern s32 stream_cache_first_sector;
extern u32 stream_cache_buffer;
extern StreamFileOpenState* stream_file_info;

extern s32 stream_file_read_cache_chunk(s32 block);
extern s32 fn_8023A818(char *file_name, StreamFileOpenState *file_info);

s32 stream_file_open(char *file_name)
{
    s32 zero;
    s32 length;

    stream_cache_buffer = (u32)(stream_cache_storage + 0x1F) & ~0x1F;
    stream_file_info = (StreamFileOpenState*)stream_file_dvd_record;

    if (fn_8023A818(file_name, stream_file_info) == 0) {
        texture_cache_error[2] = 2;
        return -1;
    }

    zero = 0;
    length = (stream_file_info->value34 + 0x1F) & ~0x1F;
    stream_file_size = length;
    stream_file_sector_count = (stream_file_size + 0x7FF) >> 11;
    stream_file_sector_offset = zero;
    stream_file_position = zero;
    stream_file_sector = zero;
    stream_cache_first_sector = -1;
    stream_cache_sector_count = zero;
    stream_cache_bytes = zero;

    if (stream_file_read_cache_chunk(0) < 0) {
        return -1;
    }

    stream_file_state = 0;
    return 0;
}

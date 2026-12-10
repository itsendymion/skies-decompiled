typedef signed int s32;

extern s32 stream_cache_chunk_sectors;
extern s32 stream_file_size;
extern s32 stream_file_sector_count;
extern s32 stream_transfer_direct;
extern s32 stream_file_state;
extern s32 stream_file_sector;
extern s32 stream_cache_bytes;
extern s32 stream_cache_sector_count;
extern s32 stream_cache_first_sector;
extern void *stream_cache_buffer;
extern void *stream_file_info;
extern s32 texture_cache_error[];

extern s32 fn_8023AB88(void *file_info, void *address, s32 length,
                       s32 offset, void *callback, s32 priority);

s32 stream_file_read_cache_chunk(s32 arg0) {
    s32 chunk;
    s32 quotient;
    s32 start;

    if (arg0 >= stream_file_sector_count || arg0 < 0) {
        return -1;
    }

    chunk = stream_cache_chunk_sectors;
    quotient = arg0 / chunk;
    start = quotient * chunk;
    if (start == stream_cache_first_sector) {
        goto done;
    }

    stream_cache_first_sector = start;
    if (stream_file_sector_count > start + chunk) {
        stream_file_sector = arg0;
        stream_cache_sector_count = chunk;
        stream_cache_bytes = chunk << 11;
        if (fn_8023AB88(stream_file_info, stream_cache_buffer,
                        chunk << 11, start << 11, 0, 2) == 0) {
            texture_cache_error[2] = 5;
            return -1;
        }
    } else {
        stream_file_sector = arg0;
        stream_cache_sector_count = stream_file_sector_count - start;
        stream_cache_bytes = stream_file_size - (start << 11);
        if (fn_8023AB88(stream_file_info, stream_cache_buffer,
                        stream_cache_bytes, start << 11, 0, 2) == 0) {
            texture_cache_error[2] = 5;
            return -1;
        }
    }

    stream_file_state = 2;
    stream_transfer_direct = 0;

done:
    return 0;
}

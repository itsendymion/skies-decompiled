typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
extern s32 stream_file_size;
extern s32 stream_file_sector_count;
extern s32 stream_file_sector_offset;
extern s32 stream_transfer_direct;
extern s32 stream_file_state;
extern s32 stream_file_sector;
extern s32 stream_file_position;
extern s32 stream_read_remaining;
extern s32 stream_cache_bytes;
extern s32 stream_cache_sector_count;
extern s32 stream_cache_first_sector;
extern u8 *stream_read_destination;
extern u8 *stream_cache_buffer;
extern void *stream_file_info;
extern s32 texture_cache_error[];
extern void stream_file_poll_transfer(void);
extern s32 stream_file_read_cache_chunk(s32);
extern void *block_copy_bytes(void *, const void *, u32);
extern void DCFlushRange(void *, u32);
extern s32 fn_8023AB88(void *, void *, s32, s32, void *, s32);

static inline s32 cached_sector(s32 sector) {
    s32 first = stream_cache_first_sector;
    s32 last = first + (stream_cache_sector_count - 1);
    if (first < 0) return -1;
    if (first <= sector && sector <= last) return 1;
    return -1;
}

s32 stream_file_read_step(void *destination, u32 size) {
    s32 pending;
    if (size == 0) return 1;
    stream_file_poll_transfer();
    switch (stream_file_state) {
    case 2:
        return 0;
    case 3:
        stream_read_remaining = size;
        stream_read_destination = destination;
        stream_file_state = 1;
    case 1:
        while (stream_file_state != 3) {
            if (stream_file_size < stream_file_position + stream_read_remaining)
                stream_read_remaining = stream_file_size - stream_file_position;
            stream_file_sector = stream_file_position >> 11;
            stream_file_sector_offset = stream_file_position & 0x7FF;
            if (stream_file_sector > stream_file_sector_count) {
                texture_cache_error[2] = 5;
                return -1;
            }
            if (cached_sector(stream_file_sector) > 0) {
                s32 available = stream_cache_bytes - stream_file_sector_offset;
                if (stream_read_remaining <= available) {
                    block_copy_bytes(stream_read_destination, stream_cache_buffer + stream_file_sector_offset, stream_read_remaining);
                    DCFlushRange(stream_read_destination, stream_read_remaining);
                    stream_read_destination = 0;
                    stream_file_position += stream_read_remaining;
                    stream_read_remaining = 0;
                    stream_file_state = 3;
                    stream_file_sector = stream_file_position >> 11;
                    stream_file_sector_offset = stream_file_position & 0x7FF;
                    if (stream_file_sector_offset == 0 && stream_file_sector < stream_file_sector_count) {
                        stream_file_read_cache_chunk(stream_file_sector);
                        stream_file_state = 0;
                    }
                    return 1;
                } else {
                    block_copy_bytes(stream_read_destination, stream_cache_buffer + stream_file_sector_offset, available);
                    DCFlushRange(stream_read_destination, available);
                    stream_file_position += available;
                    stream_read_remaining -= available;
                    stream_read_destination += available;
                }
            } else {
                pending = stream_read_remaining;
                if (pending >= 0x81F && ((u32)stream_read_destination & 31) == 0) {
                    s32 sector = stream_file_sector;
                    if (sector >= stream_file_sector_count || sector < 0) return -1;
                    stream_file_sector = sector;
                    if (fn_8023AB88(stream_file_info, stream_read_destination, pending & ~0x7FF, sector << 11, 0, 2) == 0) {
                        texture_cache_error[2] = 5;
                        return -1;
                    }
                    stream_file_state = 2;
                    stream_transfer_direct = 1;
                } else {
                    return stream_file_read_cache_chunk(stream_file_sector);
                }
                return 0;
            }
        }
        break;
    case 0:
        return 0;
    case 4:
        texture_cache_error[2] = 5;
        return -1;
    }
    return 1;
}

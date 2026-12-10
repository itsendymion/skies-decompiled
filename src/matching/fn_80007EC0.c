typedef signed int s32;

extern s32 stream_file_sector_offset;
extern s32 stream_transfer_direct;
extern s32 stream_file_state;
extern s32 stream_file_position;
extern s32 stream_read_remaining;
extern s32 stream_read_destination;
extern void *stream_file_info;

extern s32 fn_8023AC78(void *file_info);
extern s32 fn_8023CD10(void *file_info);

void stream_file_poll_transfer(void) {
    s32 result;

    if (stream_file_state == 2) {
        result = fn_8023CD10(stream_file_info);
        switch (result) {
        case 0:
            if (stream_transfer_direct == 1) {
                result = fn_8023AC78(stream_file_info);
                stream_read_remaining -= result;
                stream_file_position += result;
                stream_read_destination += result;
                if (stream_file_position == 0) {
                    stream_file_state = 3;
                } else {
                    stream_file_state = 1;
                }
            } else {
                stream_file_state = 1;
                stream_file_sector_offset = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case -1:
            stream_file_state = 4;
            break;
        }
    } else if (stream_file_state == 0) {
        result = fn_8023CD10(stream_file_info);
        switch (result) {
        case 0:
            stream_file_state = 3;
            stream_file_sector_offset = 0;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case -1:
            stream_file_state = 4;
            break;
        }
    }
}

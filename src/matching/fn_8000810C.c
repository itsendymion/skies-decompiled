typedef signed int s32;
typedef unsigned int u32;

extern s32 stream_file_read_step(void *destination, u32 size);

s32 stream_file_read_waiting(void *destination, u32 size) {
    s32 result = 0;

    while (result == 0) {
        result = stream_file_read_step(destination, size);

        if (result < 0) {
            return -1;
        }
    }

    return 1;
}

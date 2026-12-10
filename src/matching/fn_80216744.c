typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern void *memset(void *destination, int value, u32 size);
extern int fn_8023CD10(void *block);
extern void fn_8023AB88(void *file_info, void *address, u32 length, u32 offset,
                        void (*callback)(void), int priority);
extern void audio_stream_dvd_callback(void);
extern void fn_8026EEB0(u32 stream_id, u32 first_offset, u32 first_length,
                        u32 second_offset, u32 second_length);
extern void fn_802717C4(void *handle);
extern int fn_8023A8E0(void *block);

void audio_stream_refill_half(void *arg0)
{
    u8 *entry = (u8 *)arg0;
    u8 *buffer;
    u32 half_size = *(u32 *)(entry + 0x64) >> 1;
    u32 size = half_size;

    if (entry[0x6C] != 0) {
        buffer = *(u8 **)(entry + 0x60) + size;
    } else {
        buffer = *(u8 **)(entry + 0x60);
    }

    if (*(u32 *)(entry + 0x58) + half_size > *(u32 *)(entry + 0x5C)) {
        if (*(u32 *)(entry + 0x5C) > *(u32 *)(entry + 0x58)) {
            half_size = *(u32 *)(entry + 0x5C) - *(u32 *)(entry + 0x58);
            memset(buffer + half_size, 0,
                   (*(u32 *)(entry + 0x64) >> 1) - half_size);
        } else {
            memset(buffer, 0, *(u32 *)(entry + 0x64) >> 1);
            fn_8026EEB0(*(u32 *)(entry + 0x54), entry[0x6C] != 0 ?
                        *(u32 *)(entry + 0x68) >> 1 : 0,
                        *(u32 *)(entry + 0x68) >> 1, 0, 0);
            half_size = 0;
        }
    }

    if (half_size != 0) {
        if (fn_8023CD10(entry + 0x18) == 0) {
            fn_8023AB88(entry + 0x18, buffer, half_size,
                        *(u32 *)(*(u8 **)(entry + 0x10) + 8) +
                            *(u32 *)(entry + 0x58),
                        audio_stream_dvd_callback, 2);
            *(u32 *)(entry + 0x78) = 1;
            *(u32 *)(entry + 0x58) += half_size;
        }
    } else if (*(s32 *)(entry + 0x70) != 0) {
        *(s32 *)(entry + 0x70) = 0;
    } else {
        fn_802717C4(*(void **)(entry + 0x54));
        if (*(s32 *)(entry + 0x78) == 0) {
            fn_8023A8E0(entry + 0x18);
            *(u8 *)entry = 0;
        } else {
            *(u32 *)(entry + 0x7C) = 1;
        }
    }

    entry[0x6C] ^= 1;
}

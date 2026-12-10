typedef unsigned int u32;
typedef unsigned char u8;

extern void *memset(void *destination, int value, u32 size);
extern void fn_8026FED4(void *handle, u8 first, u8 second, int arg3, int arg4, int arg5);

int audio_stream_configure_slot(void *entry, void *owner, u8 first, u8 second)
{
    u8 *bytes = (u8 *)entry;
    u32 half_size;
    u32 available;

    *(void **)(bytes + 0x10) = owner;
    bytes[0x14] = first;
    bytes[0x15] = second;
    *(u32 *)(bytes + 0x70) = 1;
    *(u32 *)(bytes + 0x74) = 0;
    *(u32 *)(bytes + 0x7C) = 0;
    *(u32 *)(bytes + 0x78) = 1;
    bytes[0x6C] = 1;

    *(u32 *)(bytes + 0x64) = 0x6280;
    *(u32 *)(bytes + 0x68) = (*(u32 *)(bytes + 0x64) >> 3) * 0xE;
    if (*(u32 *)(bytes + 0x64) > 0x6280) {
        *(u32 *)(bytes + 0x64) = 0x6280;
    }

    half_size = *(u32 *)(bytes + 0x64) >> 1;
    *(u32 *)(bytes + 0x58) = half_size;
    *(u32 *)(bytes + 0x5C) = *(u32 *)((u8 *)*(void **)(bytes + 0x10) + 0x0C);
    if (*(u32 *)(bytes + 0x5C) < half_size) {
        available = *(u32 *)(bytes + 0x5C);
        memset((u8 *)*(void **)(bytes + 0x60) + *(u32 *)(bytes + 0x5C), 0,
               half_size - *(u32 *)(bytes + 0x5C));
    } else {
        available = half_size;
    }

    bytes[0] = 2;
    fn_8026FED4(*(void **)(bytes + 0x54), bytes[0x14], bytes[0x15], 0, 0, 0);
    return (int)available;
}

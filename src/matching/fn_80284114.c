typedef unsigned char u8;
typedef unsigned long u32;

typedef void (*StreamUploadCallback)(u32);

extern u32 fn_80284F94(u8 stream_handle, u32 *length);
extern void fn_80232E94(void *address, u32 length);
extern void fn_802844F0(void *main_address, u32 audio_address, u32 length,
                        u32 direction, StreamUploadCallback callback, u32 user);

void fn_80284114(void *base, u32 offset, u32 bytes, u8 stream_handle,
                 StreamUploadCallback callback, u32 user)
{
    u32 audio_address;
    u32 main_address;
    u32 length;

    audio_address = fn_80284F94(stream_handle, &length);
    bytes += offset & 31;
    offset &= ~31;
    bytes = (bytes + 31) & ~31;
    main_address = (u32)base + offset;
    fn_80232E94((void *)main_address, bytes);
    fn_802844F0((void *)main_address, audio_address + offset, bytes, 1, callback, user);
}

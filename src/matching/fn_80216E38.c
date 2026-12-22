typedef unsigned int u32;
typedef unsigned char u8;

extern u32 audio_stream_current_handle;
__declspec(section ".sdata2") extern const u8 audio_stream_path_start[];

extern u8 *fn_8025F120(u8 *dst, const u8 *src);
extern u8 *fn_8025F0B0(u8 *dst, const u8 *src);
extern u32 audio_stream_request(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u8 *arg7, u32 arg8);

/* Request the stream "/sound/<suffix>": mode 0 at 22050 Hz, mode 1 at 44100 Hz.
 * The handle (0 or slot + 0x10) is stored in audio_stream_current_handle. */
void audio_stream_request_by_name(u32 mode, u8 *suffix) {
    u8 path[0x48];

    fn_8025F120(path, audio_stream_path_start);
    /* Unbounded strcat into the 0x48-byte buffer (retail). */
    fn_8025F0B0(path, suffix);

    /* 0x5622 = 22050 Hz, 0xAC44 = 44100 Hz; the ninth argument is not read by audio_stream_request. */
    if (mode == 0) {
        audio_stream_current_handle = audio_stream_request(1, 2, 0x5622, 2, 0, 0, 0, path, 0x4000);
    } else if (mode == 1) {
        audio_stream_current_handle = audio_stream_request(1, 2, 0xAC44, 2, 0, 0, 0, path, 0x100000);
    }
}

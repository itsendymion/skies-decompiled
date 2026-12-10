typedef unsigned int u32;

extern void *audio_stream_request(u32 mode, u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                         u32 arg4, u32 arg5, u32 arg6, u32 arg7);

void *audio_stream_request_mode1(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                  u32 arg5, u32 arg6, u32 arg7)
{
    return audio_stream_request(1, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

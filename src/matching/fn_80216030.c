typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct AudioEntry {
    u8 bytes[0x80];
} AudioEntry;

extern AudioEntry audio_stream_pool[];

extern s32 fn_8023CD10(void *block);
extern void fn_8023A8E0(void *block);
extern void fn_8026FED4(u32 stream_id, u8 volume, u8 pan, int arg3, int arg4,
                        int arg5);
extern void fn_80270430(u32 stream_id, unsigned short value);
extern void fn_8026F7D8(u32 stream_id, void *values);
extern void fn_8026EEB0(u32 stream_id, u32 first_offset, u32 first_length,
                        u32 second_offset, u32 second_length);
extern void *fn_8027116C(u32 stream_id);
extern void fn_802717C4(void *handle);

void audio_stream_refill_half(void *arg0);

void audio_stream_dvd_callback(s32 result, void *file_info)
{
    AudioEntry *base = audio_stream_pool;
    u8 *entry;
    u32 index = 0;

    for (index = 0; index < 4; ++index) {
        if (base->bytes + 0x18 == file_info)
            goto found;
        ++base;
    }
    index = 4;

found:

    entry = (u8 *)audio_stream_pool + index * 0x80;
    *(u32 *)(entry + 0x78) = 0;

    if (*(s32 *)(entry + 0x7C) != 0) {
        *(s32 *)(entry + 0x7C) = 0;
        fn_8023A8E0(entry + 0x18);
        entry[0] = 0;
    } else if (fn_8023CD10(file_info) == 0) {
        switch (entry[0]) {
        case 2:
        {
            u8 *stream = *(u8 **)(entry + 8);
            s32 keep;
            if (stream != 0) {
                if (stream[0] != 3) {
                    entry[0] = 3;
                    break;
                }
                fn_8026FED4(*(u32 *)(stream + 0x54), stream[0x14],
                            stream[0x15], 0, 0, 0);
                fn_80270430(*(u32 *)(stream + 0x54),
                            *(unsigned short *)((u8 *)*(void **)(stream + 0x10) + 0x4));
                fn_8026F7D8(*(u32 *)(stream + 0x54),
                            (u8 *)*(void **)(stream + 0x10) + 0x10);
                fn_8026EEB0(*(u32 *)(stream + 0x54), 0,
                            *(u32 *)(stream + 0x68) >> 1, 0, 0);
                if (fn_8027116C(*(u32 *)(stream + 0x54)) != 0) {
                    stream[0] = 4;
                    audio_stream_refill_half(stream);
                    keep = 1;
                } else {
                    stream[0] = 0;
                    fn_8023A8E0(stream + 0x18);
                    keep = 0;
                }
                if (keep == 0) {
                    *(u32 *)(entry + 8) = 0;
                }
            }
        }
        /* fall through */
        {
            u8 *stream = *(u8 **)(entry + 0xC);
            s32 keep;
            if (stream != 0) {
                if (stream[0] != 3) {
                    entry[0] = 3;
                    break;
                }
                fn_8026FED4(*(u32 *)(stream + 0x54), stream[0x14],
                            stream[0x15], 0, 0, 0);
                fn_80270430(*(u32 *)(stream + 0x54),
                            *(unsigned short *)((u8 *)*(void **)(stream + 0x10) + 0x4));
                fn_8026F7D8(*(u32 *)(stream + 0x54),
                            (u8 *)*(void **)(stream + 0x10) + 0x10);
                fn_8026EEB0(*(u32 *)(stream + 0x54), 0,
                            *(u32 *)(stream + 0x68) >> 1, 0, 0);
                if (fn_8027116C(*(u32 *)(stream + 0x54)) != 0) {
                    stream[0] = 4;
                    audio_stream_refill_half(stream);
                    keep = 1;
                } else {
                    stream[0] = 0;
                    fn_8023A8E0(stream + 0x18);
                    keep = 0;
                }
                if (keep == 0) {
                    *(u32 *)(entry + 0xC) = 0;
                }
            }
        }
        {
            s32 keep;
            fn_8026FED4(*(u32 *)(entry + 0x54), entry[0x14], entry[0x15], 0, 0, 0);
            fn_80270430(*(u32 *)(entry + 0x54),
                        *(unsigned short *)((u8 *)*(void **)(entry + 0x10) + 0x4));
            fn_8026F7D8(*(u32 *)(entry + 0x54),
                        (u8 *)*(void **)(entry + 0x10) + 0x10);
            fn_8026EEB0(*(u32 *)(entry + 0x54), 0,
                        *(u32 *)(entry + 0x68) >> 1, 0, 0);
            if (fn_8027116C(*(u32 *)(entry + 0x54)) != 0) {
                entry[0] = 4;
                audio_stream_refill_half(entry);
                keep = 1;
            } else {
                entry[0] = 0;
                fn_8023A8E0(entry + 0x18);
                keep = 0;
            }
            if (keep == 0) {
                if (*(u8 **)(entry + 8) != 0) {
                    *(u32 *)(*(u8 **)(entry + 8) + 0xC) = 0;
                }
                if (*(u8 **)(entry + 0xC) != 0) {
                    *(u32 *)(*(u8 **)(entry + 0xC) + 8) = 0;
                }
            }
            break;
        }
        case 4:
            fn_8026EEB0(*(u32 *)(entry + 0x54),
                         entry[0x6C] != 0 ? 0 : *(u32 *)(entry + 0x68) >> 1,
                         *(u32 *)(entry + 0x68) >> 1, 0, 0);
            break;
        }
    } else {
        if (entry[0] == 4) {
            fn_802717C4(*(void **)(entry + 0x54));
        }
        fn_8023A8E0(entry + 0x18);
        entry[0] = 0;
        if (*(u8 **)(entry + 8) != 0) {
            *(u32 *)(*(u8 **)(entry + 8) + 0xC) = 0;
        }
        if (*(u8 **)(entry + 0xC) != 0) {
            *(u32 *)(*(u8 **)(entry + 0xC) + 8) = 0;
        }
    }
}

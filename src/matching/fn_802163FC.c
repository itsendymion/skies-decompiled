#include "audio_stream_callback.h"

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AudioStreamTransferCallbackStream AudioStreamTransferCallbackStream;

struct AudioStreamTransferCallbackStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    AudioStreamTransferCallbackStream *partner_08;
    AudioStreamTransferCallbackStream *partner_0C;
    void *owner_10;
    u8 first_14;
    u8 second_15;
    u8 pad_16[2];
    u8 file_info_18[0x3C];
    void *handle_54;
    u8 pad_58[0x10];
    u32 size_68;
    u8 pad_6C[8];
    s32 stopped_74;
    s32 pending_78;
    s32 release_7C;
};

typedef struct AudioStreamTransferCallbackPool {
    AudioStreamTransferCallbackStream slots_00[4];
    u32 next_200;
    u32 saved_interrupts_204;
    u32 lock_depth_208;
} AudioStreamTransferCallbackPool;

extern AudioStreamTransferCallbackPool audio_stream_pool;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern s32 fn_8023CD10(void *file_info);
extern void audio_stream_refill_half(AudioStreamTransferCallbackStream *stream);
extern void fn_802717C4(void *handle);
extern void fn_8023A8E0(void *file_info);
extern void fn_8026FED4(void *handle, u8 first, u8 second, s32 arg3, s32 arg4, s32 arg5);

static inline void lock_pool(AudioStreamTransferCallbackPool *pool)
{
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(AudioStreamTransferCallbackPool *pool)
{
    if (pool->lock_depth_208 != 0) {
        if (--pool->lock_depth_208 == 0) {
            OSRestoreInterrupts(audio_stream_pool.saved_interrupts_204);
        }
    }
}

static inline u32 find_stream(u32 id)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        if (audio_stream_pool.slots_00[i].used_00 != 0 && id == audio_stream_pool.slots_00[i].id_04) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

static inline void stop_stream(AudioStreamTransferCallbackStream *stream)
{
    if (stream->used_00 != 0 && stream->stopped_74 == 0) {
        fn_8026FED4(stream->handle_54, 0, stream->second_15, 0, 0, 0);
        stream->stopped_74 = 1;
        fn_802717C4(stream->handle_54);
        if (stream->pending_78 == 0) {
            fn_8023A8E0(stream->file_info_18);
            stream->used_00 = 0;
        } else {
            stream->release_7C = 1;
        }
    }
}

u32 audio_stream_transfer_callback(void *first_buffer, u32 first_length,
                void *second_buffer, u32 second_length, u32 user)
{
    AudioStreamTransferCallbackStream *stream = (AudioStreamTransferCallbackStream *)user;
    s32 status;
    u32 found;
    AudioStreamTransferCallbackStream *slot;

    status = fn_8023CD10(stream->file_info_18);
    if (status != 0 && status != 1 && status != 2) {
        /* The spans are discarded on this path. Use the second length
         * variable to hold the stream ID during cleanup. */
        second_length = stream->id_04;
        lock_pool(&audio_stream_pool);
        found = find_stream(second_length);
        if (found != 0xFFFFFFFF) {
            slot = &audio_stream_pool.slots_00[found];
            stop_stream(slot);
            if (audio_stream_pool.slots_00[found].partner_08 != 0) {
                stop_stream(audio_stream_pool.slots_00[found].partner_08);
            }
            if (audio_stream_pool.slots_00[found].partner_0C != 0) {
                stop_stream(audio_stream_pool.slots_00[found].partner_0C);
            }
        }
        unlock_pool(&audio_stream_pool);
        return 0;
    }
    if (stream->stopped_74 != 0) {
        fn_802717C4(stream->handle_54);
        if (stream->pending_78 == 0) {
            fn_8023A8E0(stream->file_info_18);
            stream->used_00 = 0;
        } else {
            stream->release_7C = 1;
        }
        return 0;
    }
    if (first_length + second_length < stream->size_68 >> 1) {
        return 0;
    }
    audio_stream_refill_half(stream);
    return stream->size_68 >> 1;
}

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SoundHandleIsPlayingStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    u8 pad_08[0x68];
    s32 playing_70;
    u8 pad_74[0x0C];
} SoundHandleIsPlayingStream;

typedef struct SoundHandleIsPlayingPool {
    SoundHandleIsPlayingStream slots_00[4];
    u32 next_200;
    u32 saved_interrupts_204;
    u32 lock_depth_208;
} SoundHandleIsPlayingPool;

typedef struct SoundHandleIsPlayingSlot {
    u32 handle_00;
    s32 index_04;
    s32 age_08;
    s32 state_0C;
    u8 volume_10;
    u8 pad_11[3];
} SoundHandleIsPlayingSlot;

/* Two of the stream module's translation-unit-local objects (the stream slot
 * pool and the six playback slots); with only two referenced objects retail
 * addresses them by name. */
static SoundHandleIsPlayingPool audio_stream_pool;
static SoundHandleIsPlayingSlot sound_effect_slots[6];

extern u32 audio_stream_channel_handles[2];
extern u32 music_sequence_handle;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern u32 fn_8026DB6C(u32 handle);

static inline void lock_pool(SoundHandleIsPlayingPool *pool)
{
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(SoundHandleIsPlayingPool *pool)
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

/* Whether the stream with this id is playing: looked up under the pool lock;
 * only a used stream with its playing flag set counts. */
static inline s32 stream_playing(u32 id)
{
    u32 found;
    s32 playing;

    playing = 0;
    lock_pool(&audio_stream_pool);
    found = find_stream(id);
    if (found != 0xFFFFFFFF) {
        playing = audio_stream_pool.slots_00[found].used_00 && audio_stream_pool.slots_00[found].playing_70;
    }
    unlock_pool(&audio_stream_pool);
    return playing;
}

u32 sound_handle_is_playing(u32 handle)
{
    u32 id;
    u32 result;
    SoundHandleIsPlayingSlot *slot;
    s32 i;

    if (handle == 1) {
        return music_sequence_handle != 0xFFFFFFFF;
    }
    if ((handle & 0xFFFE) == 0x10) {
        id = audio_stream_channel_handles[handle - 0x10];
        result = id != 0xFFFFFFFF;
        if (result) {
            result = stream_playing(id) != 0;
        }
        return result;
    }
    if (handle >= 0x100) {
        slot = sound_effect_slots;
        for (i = 0; i < 6; i++, slot++) {
            if (slot->handle_00 == handle - 0x100) {
                return fn_8026DB6C(slot->handle_00);
            }
        }
    }
    return 0;
}

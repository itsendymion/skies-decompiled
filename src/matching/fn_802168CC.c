typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct AudioStreamOpenPairedOwner {
    char *path_00;
    u8 pad_04[4];
    u32 offset_08;
} AudioStreamOpenPairedOwner;

typedef struct AudioStreamOpenPairedSlot {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    struct AudioStreamOpenPairedSlot *partner_08;
    struct AudioStreamOpenPairedSlot *partner_0C;
    AudioStreamOpenPairedOwner *owner_10;
    u8 pad_14[4];
    u8 file_info_18[0x48];
    void *buffer_60;
    u8 pad_64[0x1C];
} AudioStreamOpenPairedSlot;

typedef struct AudioStreamOpenPairedPool {
    AudioStreamOpenPairedSlot slots_00[4];
    u32 next_200;
    u32 saved_interrupts_204;
    u32 lock_depth_208;
} AudioStreamOpenPairedPool;

extern AudioStreamOpenPairedPool audio_stream_pool;

extern int DVDGetDriveStatus(void);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern u32 audio_stream_claim_slot(AudioStreamOpenPairedSlot **out);
extern u32 audio_stream_configure_slot(AudioStreamOpenPairedSlot *entry, void *owner, u8 first, u8 second);
extern s32 fn_8023A818(char *path, void *file_info);
extern void fn_8023AB88(void *file_info, void *address, u32 length, u32 offset,
                        void (*callback)(void), int priority);
extern void audio_stream_dvd_callback(void);

static inline void lock_pool(AudioStreamOpenPairedPool *pool) {
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(AudioStreamOpenPairedPool *pool) {
    if (pool->lock_depth_208 != 0) {
        if (--pool->lock_depth_208 == 0) {
            OSRestoreInterrupts(audio_stream_pool.saved_interrupts_204);
        }
    }
}

static inline void start_stream_pair(AudioStreamOpenPairedSlot **first_slot, AudioStreamOpenPairedSlot **second_slot,
                                     void *owner_a, void *owner_b, u8 kind) {
    u32 length_a;
    u32 length_b;

    (*first_slot)->partner_08 = *second_slot;
    (*second_slot)->partner_0C = *first_slot;
    length_a = audio_stream_configure_slot(*first_slot, owner_a, kind, 0);
    length_b = audio_stream_configure_slot(*second_slot, owner_b, kind, 0x7F);
    unlock_pool(&audio_stream_pool);
    fn_8023A818((*first_slot)->owner_10->path_00, (*first_slot)->file_info_18);
    fn_8023A818((*second_slot)->owner_10->path_00, (*second_slot)->file_info_18);
    fn_8023AB88((*first_slot)->file_info_18, (*first_slot)->buffer_60, length_a,
                (*first_slot)->owner_10->offset_08, audio_stream_dvd_callback, 2);
    fn_8023AB88((*second_slot)->file_info_18, (*second_slot)->buffer_60, length_b,
                (*second_slot)->owner_10->offset_08, audio_stream_dvd_callback, 2);
}

u32 audio_stream_open_paired(void *owner_a, void *owner_b, u8 kind) {
    AudioStreamOpenPairedSlot *second;
    AudioStreamOpenPairedSlot *first;
    u32 id;
    int status;

    status = DVDGetDriveStatus();
    if (status != 0 && status != 1) {
        return 0xFFFFFFFFU;
    }

    lock_pool(&audio_stream_pool);
    id = audio_stream_claim_slot(&first);
    if (id != 0xFFFFFFFFU) {
        if (audio_stream_claim_slot(&second) != 0xFFFFFFFFU) {
            start_stream_pair(&first, &second, owner_a, owner_b, kind);
            return id;
        }
        id = 0xFFFFFFFFU;
        first->used_00 = 0;
    }
    unlock_pool(&audio_stream_pool);
    return id;
}

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AudioStreamClaimSlotSlot {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    s32 a_08;
    s32 b_0C;
    u8 pad_10[0x70];
} AudioStreamClaimSlotSlot;

typedef struct AudioStreamClaimSlotPool {
    AudioStreamClaimSlotSlot slots_00[4];
    u32 next_200;
} AudioStreamClaimSlotPool;

extern AudioStreamClaimSlotPool audio_stream_pool;

s32 audio_stream_claim_slot(AudioStreamClaimSlotSlot **out)
{
    s32 i;
    s32 k;
    u32 id;

    for (i = 0; i < 4; i++) {
        if (audio_stream_pool.slots_00[i].used_00 == 0) {
            do {
                id = audio_stream_pool.next_200++;
                if (id == 0xFFFFFFFF) {
                    id = audio_stream_pool.next_200++;
                }
                for (k = 0; k < 4; k++) {
                    if (audio_stream_pool.slots_00[k].used_00 != 0 && audio_stream_pool.slots_00[k].id_04 == id) {
                        break;
                    }
                }
            } while ((u32)k != 4);
            audio_stream_pool.slots_00[i].used_00 = 1;
            audio_stream_pool.slots_00[i].id_04 = id;
            audio_stream_pool.slots_00[i].a_08 = 0;
            audio_stream_pool.slots_00[i].b_0C = 0;
            *out = &audio_stream_pool.slots_00[i];
            return id;
        }
    }
    return -1;
}

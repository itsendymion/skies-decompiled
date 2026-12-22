#define DVDClose fn_8023A8E0
#define DVDOpen fn_8023A818
#define DVDReadAsyncPrio fn_8023AB88
#define DVDGetCommandBlockStatus fn_8023CD10
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <string.h>

#include "audio_stream_request.h"

typedef struct AudioStreamRequestStream AudioStreamRequestStream;

struct AudioStreamRequestStream {
    u8 used_00;
    u8 pad_01[3];
    u32 id_04;
    AudioStreamRequestStream *partner_08;
    AudioStreamRequestStream *partner_0C;
    void *owner_10;
    u8 first_14;
    u8 second_15;
    u8 pad_16[2];
    DVDFileInfo file_info_18;
    u32 handle_54;
    u8 pad_58[0x1C];
    s32 stopped_74;
    s32 pending_78;
    s32 release_7C;
};

typedef struct AudioStreamRequestPool {
    AudioStreamRequestStream slots_00[4];
    u32 next_200;
    BOOL saved_interrupts_204;
    u32 lock_depth_208;
} AudioStreamRequestPool;

typedef struct AudioStreamRequestHeader {
    u8 pad_00[4];
    u32 nibble_count;
    u32 sample_rate;
    u8 pad_0C[0x10];
    s16 coefficients_1C[8][2];
    u8 pad_3C[0x24];
} AudioStreamRequestHeader;

typedef struct AudioStreamRequestHeaders {
    AudioStreamRequestHeader halves_00[2];
} AudioStreamRequestHeaders;

/* The stream module's private state, held together in one section base by
 * retail (translation-unit-local objects): the two name pairs, the stream
 * records, the loaded file headers and the stream slot pool. */
static char audio_stream_right_names[2][0x20];
static char lbl_80314900[2][0x20];
static AudioStreamRequest audio_stream_requests[2];
static AudioStreamRequestHeaders lbl_80314A00[2];
static AudioStreamRequestPool audio_stream_pool;

extern u32 audio_stream_channel_next;
extern u32 audio_stream_channel_handles[2];
__declspec(section ".sdata2") extern const char audio_left_channel_suffix[];
__declspec(section ".sdata2") extern const char audio_right_channel_suffix[];

extern void fn_8026FED4(u32 handle, u8 volume, u8 pan, u8 surround, u8 aux_a, u8 aux_b);
extern void fn_802717C4(u32 handle);
extern char *fn_8025F0B0(char *dst, const char *src);
extern void system_poll_reset_and_disc(s32 arg0);
extern s32 disc_error_message_for_status(void);
extern s32 disc_error_show_until_recovered(void);

static inline void lock_pool(AudioStreamRequestPool *pool)
{
    if (pool->lock_depth_208++ == 0) {
        audio_stream_pool.saved_interrupts_204 = OSDisableInterrupts();
    }
}

static inline void unlock_pool(AudioStreamRequestPool *pool)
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

static inline void stop_stream(AudioStreamRequestStream *stream)
{
    if (stream->used_00 != 0 && stream->stopped_74 == 0) {
        fn_8026FED4(stream->handle_54, 0, stream->second_15, 0, 0, 0);
        stream->stopped_74 = 1;
        fn_802717C4(stream->handle_54);
        if (stream->pending_78 == 0) {
            DVDClose(&stream->file_info_18);
            stream->used_00 = 0;
        } else {
            stream->release_7C = 1;
        }
    }
}

static inline void load_half(DVDFileInfo *file_info, void *address)
{
    DVDReadAsyncPrio(file_info, address, 0x60, 0, 0, 2);
    while (DVDGetCommandBlockStatus(&file_info->cb) != 0) {
        system_poll_reset_and_disc(0);
        if (disc_error_message_for_status() != -1) {
            disc_error_show_until_recovered();
        }
    }
    DVDClose(file_info);
}

/* Matching-only emission-order aid: the retail unit lays the name pairs, the
 * records and the headers out before the slot pool because earlier functions
 * of the unit touch them first; the selector drops this helper's text. */
void *fn_802159E0_tables(u32 which)
{
    switch (which) {
    case 0:
        return audio_stream_right_names;
    case 1:
        return lbl_80314900;
    case 2:
        return audio_stream_requests;
    default:
        return lbl_80314A00;
    }
}

static inline void stop_previous(s32 index)
{
    u32 found;
    AudioStreamRequestStream *stream;
    u32 id;
    u32 *slot = &audio_stream_channel_handles[index];

    id = *slot;
    if (id != 0xFFFFFFFF) {
        lock_pool(&audio_stream_pool);
        found = find_stream(id);
        if (found != 0xFFFFFFFF) {
            stream = &audio_stream_pool.slots_00[found];
            stop_stream(stream);
            stream = audio_stream_pool.slots_00[found].partner_08;
            if (stream != 0) {
                stop_stream(stream);
            }
            stream = audio_stream_pool.slots_00[found].partner_0C;
            if (stream != 0) {
                stop_stream(stream);
            }
        }
        unlock_pool(&audio_stream_pool);
        *slot = 0xFFFFFFFF;
    }
}

static inline u32 load_streams(s32 index)
{
    AudioStreamRequest *record;
    AudioStreamRequestHeaders *header;
    DVDFileInfo file_info;

    record = &audio_stream_requests[index];
    record->channels[0].filename = 0;
    if (DVDOpen(lbl_80314900[index], &file_info) == 0) {
        return 0;
    }
    header = &lbl_80314A00[index];
    load_half(&file_info, header);
    if (DVDOpen(audio_stream_right_names[index], &file_info) == 0) {
        return 0;
    }
    load_half(&file_info, &header->halves_00[1]);
    memcpy(record->channels[0].coefficients, header->halves_00[0].coefficients_1C,
           sizeof(record->channels[0].coefficients));
    record->channels[0].filename = lbl_80314900[index];
    audio_stream_requests[index].channels[0].sample_rate = (s16)lbl_80314A00[index].halves_00[0].sample_rate;
    audio_stream_requests[index].channels[0].aligned_data_bytes = (lbl_80314A00[index].halves_00[0].nibble_count >> 1) & ~0x1F;
    audio_stream_requests[index].channels[0].data_offset = 0x60;
    memcpy(record->channels[1].coefficients, header->halves_00[1].coefficients_1C,
           sizeof(record->channels[1].coefficients));
    audio_stream_requests[index].channels[1].filename = audio_stream_right_names[index];
    audio_stream_requests[index].channels[1].sample_rate = (s16)lbl_80314A00[index].halves_00[1].sample_rate;
    audio_stream_requests[index].channels[1].aligned_data_bytes = (lbl_80314A00[index].halves_00[1].nibble_count >> 1) & ~0x1F;
    audio_stream_requests[index].channels[1].data_offset = 0x60;
    return index + 0x10;
}

u32 audio_stream_request(u32 mode, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6,
                char *name)
{
    s32 index;
    s32 count;
    char *out_right;
    char *out_left;
    char c;
    char *src;

    index = audio_stream_channel_next;
    audio_stream_channel_next = index ^ 1;
    stop_previous(index);
    count = 0;
    out_left = lbl_80314900[index];
    out_right = audio_stream_right_names[index];
    src = name;
    while ((c = *src) != 0 && c != '.') {
        *out_left++ = c;
        count++;
        *out_right++ = *src++;
    }
    lbl_80314900[index][count - 1] = 0;
    audio_stream_right_names[index][count - 1] = 0;
    fn_8025F0B0(lbl_80314900[index], audio_left_channel_suffix);
    fn_8025F0B0(audio_stream_right_names[index], audio_right_channel_suffix);
    return load_streams(index);
}

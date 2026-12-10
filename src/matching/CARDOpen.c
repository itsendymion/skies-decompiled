typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;

typedef void (*CARDCallback)(s32 channel, s32 result);
typedef void (*DSPCallback)(void *task);

typedef struct DSPTaskInfo {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16 *iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16 *dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct DSPTaskInfo *next;
    struct DSPTaskInfo *prev;
    s64 t_context;
    s64 t_task;
} DSPTaskInfo;

typedef struct OSThreadQueue {
    void *head;
    void *tail;
} OSThreadQueue;

typedef struct OSAlarm {
    void *handler;
    u32 tag;
    s64 fire;
    struct OSAlarm *prev;
    struct OSAlarm *next;
    s64 period;
    s64 start;
} OSAlarm;

typedef struct CARDDir {
    u8 game_name[4];
    u8 company[2];
    u8 banner_format;
    u8 reserved0;
    u8 file_name[32];
    u32 modified_time;
    u32 image_offset;
    u16 icon_format;
    u16 icon_speed;
    u8 permission;
    u8 copy_count;
    u16 start_block;
    u16 length;
    u16 reserved1;
    u32 comment_offset;
} CARDDir;

typedef struct CARDFileInfo {
    s32 channel;
    s32 file_number;
    s32 offset;
    s32 length;
    u16 current_block;
    u16 padding;
} CARDFileInfo;

typedef struct CARDControl {
    s32 attached;
    s32 result;
    u16 size;
    u16 page_size;
    s32 sector_size;
    u16 block_count;
    u16 vendor_id;
    s32 latency;
    u8 id[12];
    s32 mount_step;
    s32 format_step;
    u32 scramble;
    DSPTaskInfo task;
    void *work_area;
    CARDDir *current_directory;
    u16 *current_fat;
    OSThreadQueue thread_queue;
    u8 command[9];
    s32 command_length;
    volatile u32 mode;
    s32 retry;
    s32 repeat;
    u32 address;
    void *buffer;
    s32 transferred;
    u16 free_block;
    u16 start_block;
    CARDFileInfo *file_info;
    CARDCallback extension_callback;
    CARDCallback transfer_callback;
    CARDCallback exi_callback;
    CARDCallback api_callback;
    CARDCallback data_callback;
    CARDCallback erase_callback;
    CARDCallback unlock_callback;
    OSAlarm alarm;
    u32 card_id;
    const void *disk_id;
} CARDControl;

extern u8 lbl_80318580[];

s32 fn_80245844(s32 channel, CARDControl **card_out);
s32 fn_802458FC(CARDControl *card, s32 result);
CARDDir *fn_802474C4(CARDControl *card);
s32 fn_80249898(CARDDir *entry, const char *file_name);
s32 fn_8025C6C4(const void *left, const void *right, u32 length);

static inline s32 Access(CARDControl *card, CARDDir *entry)
{
    if (entry->game_name[0] == 0xFF) {
        return -4;
    }

    if (card->disk_id == lbl_80318580
        || (fn_8025C6C4(entry->game_name, card->disk_id, 4) == 0
            && fn_8025C6C4(entry->company,
                           (u8 *)card->disk_id + 4, 2) == 0)) {
        return 0;
    }
    return -10;
}

static inline s32 GetFileNo(CARDControl *card, const char *file_name,
                            s32 *file_number_out)
{
    CARDDir *directory;
    CARDDir *entry;
    s32 file_number;
    s32 result;

    if (!card->attached) {
        return -3;
    }

    directory = fn_802474C4(card);
    for (file_number = 0; file_number < 127; file_number++) {
        entry = &directory[file_number];
        result = Access(card, entry);
        if (result < 0) {
            continue;
        }
        if (fn_80249898(entry, file_name)) {
            *file_number_out = file_number;
            return 0;
        }
    }
    return -4;
}

s32 fn_80249B18(s32 channel, const char *file_name, CARDFileInfo *file_info)
{
    CARDControl *card;
    s32 file_number;
    s32 result;
    CARDDir *directory;
    CARDDir *entry;

    file_info->channel = -1;
    result = fn_80245844(channel, &card);
    if (result < 0) {
        return result;
    }

    result = GetFileNo(card, file_name, &file_number);
    if (result >= 0) {
        directory = fn_802474C4(card);
        entry = &directory[file_number];
        if (entry->start_block < 5 || entry->start_block >= card->block_count) {
            result = -6;
        } else {
            file_info->channel = channel;
            file_info->file_number = file_number;
            file_info->offset = 0;
            file_info->current_block = entry->start_block;
        }
    }

    return fn_802458FC(card, result);
}

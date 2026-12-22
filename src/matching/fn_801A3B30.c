typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MemoryCardWriteSaveImage {
    u8 pad_00[8];
    void *data_08;
} MemoryCardWriteSaveImage;

typedef struct MemoryCardWriteSavePalette {
    MemoryCardWriteSaveImage *texture_00;
    MemoryCardWriteSaveImage *palette_04;
} MemoryCardWriteSavePalette;

typedef struct MemoryCardWriteSaveProgress {
    u8 pad_00[0x0C];
    u32 transferred_0C;
    u32 total_10;
    u8 pad_14[0x3C];
} MemoryCardWriteSaveProgress;

typedef struct MemoryCardWriteSaveFileInfo {
    s32 channel;
    s32 file_number;
    u8 pad_08[0x0C];
} MemoryCardWriteSaveFileInfo;

typedef struct MemoryCardWriteSaveStat {
    u8 pad_00[0x2E];
    u8 bannerFormat;
    u8 pad_2F;
    u32 iconAddr;
    u16 iconFormat;
    u16 iconSpeed;
    u32 commentAddr;
    u8 pad_3C[0x30];
} MemoryCardWriteSaveStat;

typedef struct MemoryCardWriteSaveDescriptor {
    u8 *buffer_00;
    char name_04[0x18];
} MemoryCardWriteSaveDescriptor;

typedef struct MemoryCardWriteSaveState {
    u8 pad_00;
    u8 existing_01;
    u8 pad_02[2];
    u8 channel_04;
    u8 pad_05[2];
    u8 slot_07;
    u8 pad_08;
    u8 mode_09;
    u8 pad_0A[0x12];
    f32 progress_1C;
    u8 pad_20[0x238];
    MemoryCardWriteSaveDescriptor *descriptor_258;
    u8 pad_25C[8];
    s32 transferred_264;
    u32 phase_268;
} MemoryCardWriteSaveState;

typedef struct MemoryCardWriteSaveObject {
    u8 pad_00[0x24];
    MemoryCardWriteSaveState *state_24;
} MemoryCardWriteSaveObject;

#define CARD_STAT_BANNER_MASK 0x03
#define CARD_STAT_ANIM_MASK 0x04
#define CARD_STAT_ICON_MASK 0x03
#define CARD_STAT_SPEED_MASK 0x03
#define CARDSetBannerFormat(stat, f) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_BANNER_MASK) | (f)))
#define CARDSetIconAnim(stat, f) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_ANIM_MASK) | (f)))
#define CARDSetIconFormat(stat, n, f) \
    ((stat)->iconFormat = (u16)(((stat)->iconFormat & ~(CARD_STAT_ICON_MASK << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARDSetIconSpeed(stat, n, f) \
    ((stat)->iconSpeed = (u16)(((stat)->iconSpeed & ~(CARD_STAT_SPEED_MASK << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARDSetIconAddress(stat, addr) ((stat)->iconAddr = (u32)(addr))
#define CARDSetCommentAddress(stat, addr) ((stat)->commentAddr = (u32)(addr))

extern void *card_work_areas[2];
extern void *memory_card_banner_tpl;
extern void *memory_card_icon_tpl;
extern const char save_comment_text[];

extern s32 memory_card_mount_and_check(s32 channel, s32 *status);
extern s32 fn_8024A88C(s32 channel, const char *name, void *callback);
extern s32 fn_80245960(s32 channel);
extern s32 fn_80249E1C(s32 channel, const char *name, s32 size, MemoryCardWriteSaveFileInfo *file_info,
                       void *callback);
extern s32 fn_8024AB94(s32 channel, s32 file_number, MemoryCardWriteSaveStat *stat);
extern s32 fn_8024B18C(s32 channel, s32 file_number, s32 attributes);
extern s32 fn_802470A8(s32 channel);
extern s32 fn_8024A6D4(MemoryCardWriteSaveFileInfo *file_info, void *buffer, s32 length, s32 offset,
                       void *callback);
extern s32 fn_8024AE34(s32 channel, s32 file_number, MemoryCardWriteSaveStat *stat);
extern s32 fn_80249C90(MemoryCardWriteSaveFileInfo *file_info);
extern s32 fn_80249008(s32 channel);
extern void reset_button_track(void);
extern void arena_free_list0_clone(void *payload);
extern void fn_8025F120(void *destination, const char *source);
extern void memory_card_format_slot_label(s32 slot, s32 value, void *destination, s32 length);
extern MemoryCardWriteSavePalette *tpl_get_image(void *resource, s32 index);
extern void *memcpy(void *destination, const void *source, u32 size);

/* The memory-card module's private state (owned by the memory_card_private_state unit);
 * addressing it from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static MemoryCardWriteSaveStat save_card_status;
static MemoryCardWriteSaveFileInfo lbl_80308164;
static u8 save_file_name[0x20];
static u16 save_header_selection[6];
static u32 card_transfer_descriptor[10];
static MemoryCardWriteSaveProgress card_channel_records[2];

/* Matching-only emission-order aid: the unit's earlier functions touch these
 * objects in address order; the function selector drops this helper's text. */
void *fn_801A3B30_state(s32 which)
{
    switch (which) {
    case 0:
        return &save_card_status;
    case 1:
        return &lbl_80308164;
    case 2:
        return save_file_name;
    case 3:
        return save_header_selection;
    case 4:
        return card_transfer_descriptor;
    default:
        return card_channel_records;
    }
}

static inline void unmount_channel(s32 channel)
{
    if (card_work_areas[channel]) {
        s32 status;

        reset_button_track();
        status = fn_80249008(channel);
        if (status == 0 || status == -3) {
            arena_free_list0_clone(card_work_areas[channel]);
            card_work_areas[channel] = 0;
        }
    }
}

static inline void set_metadata(MemoryCardWriteSaveStat *stat)
{
    CARDSetCommentAddress(stat, 0);
    CARDSetIconAddress(stat, 0x40);
    CARDSetBannerFormat(stat, 1);
    CARDSetIconAnim(stat, 0);
    CARDSetIconFormat(stat, 0, 1);
    CARDSetIconSpeed(stat, 0, 3);
    CARDSetIconSpeed(stat, 1, 0);
}

static inline s32 fetch_status(s32 channel)
{
    s32 result;
    s32 file_number = lbl_80308164.file_number;

    do {
        reset_button_track();
        result = fn_8024AB94(channel, file_number, &save_card_status);
    } while (result == -1);
    return result;
}

/* Same steps as memory_card_private_state, inlined here as in retail. */
static inline s32 finish_transfer(s32 channel, MemoryCardWriteSaveObject *object)
{
    s32 result;
    s32 status;
    MemoryCardWriteSaveProgress *entry = &card_channel_records[channel];

    entry->total_10 = 0x6000;
    if (!object->state_24->existing_01) {
        entry->total_10 += 0x2000;
    }
    entry->transferred_0C = fn_802470A8(channel) - object->state_24->transferred_264;
    result = fn_80245960(channel);
    if (result == 0) {
        if (!object->state_24->existing_01) {
            do {
                result = fn_8024AE34(channel, lbl_80308164.file_number, &save_card_status);
            } while (result == -1);
        }
        fn_80249C90(&lbl_80308164);
        if (card_work_areas[channel]) {
            reset_button_track();
            status = fn_80249008(channel);
            if (status == 0 || status == -3) {
                arena_free_list0_clone(card_work_areas[channel]);
                card_work_areas[channel] = 0;
            }
        }
    }
    return result;
}

s32 memory_card_write_save(MemoryCardWriteSaveObject *object, s32 *output)
{
    s32 status;
    u8 *buffer;
    s32 channel;
    s32 done;
    s32 cleanup;

    done = 0;
    cleanup = 0;
    buffer = object->state_24->descriptor_258->buffer_00;
    channel = object->state_24->channel_04;

    switch (object->state_24->phase_268) {
    case 0:
        if (!memory_card_mount_and_check(channel, &status)) {
            done = 1;
        } else {
            object->state_24->phase_268 = object->state_24->mode_09 == 2 ? 1 : 3;
        }
        break;

    case 1:
        status = fn_8024A88C(channel, object->state_24->descriptor_258->name_04, 0);
        if (status == 0 || status == -1) {
            object->state_24->phase_268 = 2;
        } else {
            done = 1;
            cleanup = 1;
        }
        break;

    case 2:
        status = fn_80245960(channel);
        if (status == 0) {
            object->state_24->phase_268 = 3;
        } else if (status != -1) {
            done = 1;
            cleanup = 1;
        }
        break;

    case 3:
        status = fn_80249E1C(channel, object->state_24->descriptor_258->name_04, 0x6000,
                             &lbl_80308164, 0);
        if (status == 0 || status == -1) {
            object->state_24->phase_268 = 4;
        } else {
            done = 1;
            cleanup = 1;
        }
        /* Retail continues directly into polling, including after a create error. */

    case 4:
        status = fn_80245960(channel);
        if (status == 0) {
            object->state_24->phase_268 = 5;
        } else if (status != -1) {
            done = 1;
            cleanup = 1;
        }
        break;

    case 5:
        status = fetch_status(channel);
        if (status != 0) {
            done = 1;
            cleanup = 1;
        }
        do {
            status = fn_8024B18C(channel, lbl_80308164.file_number, 4);
        } while (status == -1);
        if (status == 0) {
            object->state_24->phase_268 = 6;
        } else {
            done = 1;
            cleanup = 1;
        }
        break;

    case 6: {
        MemoryCardWriteSavePalette *palette;

        fn_8025F120(buffer, save_comment_text);
        memory_card_format_slot_label(object->state_24->slot_07 + 1, *(u16 *)(buffer + 0x4628), buffer + 0x20, 0x20);
        if (memory_card_banner_tpl) {
            palette = tpl_get_image(memory_card_banner_tpl, 0);
            memcpy(buffer + 0x40, palette->texture_00->data_08, 0xC00);
            memcpy(buffer + 0xC40, palette->palette_04->data_08, 0x200);
        }
        if (memory_card_icon_tpl) {
            palette = tpl_get_image(memory_card_icon_tpl, 0);
            memcpy(buffer + 0xE40, palette->texture_00->data_08, 0x400);
            memcpy(buffer + 0x1240, palette->palette_04->data_08, 0x200);
            set_metadata(&save_card_status);
        }
        object->state_24->phase_268 = 7;
        break;
    }

    case 7:
        object->state_24->transferred_264 = fn_802470A8(channel);
        status = fn_8024A6D4(&lbl_80308164, buffer, 0x6000, 0, 0);
        if (status != -1 && status != 0) {
            done = 1;
            cleanup = 1;
        } else {
            object->state_24->phase_268 = 8;
        }
        break;

    case 8:
        status = finish_transfer(channel, object);
        object->state_24->progress_1C =
            (f32)card_channel_records[channel].transferred_0C / (f32)card_channel_records[channel].total_10;
        if (status == 0) {
            object->state_24->phase_268 = 9;
            done = 1;
            cleanup = 1;
        } else if (status != -1) {
            done = 1;
            cleanup = 1;
        }
        break;
    }

    if (cleanup) {
        unmount_channel(channel);
    }
    if (output) {
        *output = status;
    }
    return done;
}

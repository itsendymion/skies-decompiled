typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MemoryCardPrivateStateEntry {
    u8 pad_00[0x0C];
    s32 offset_0C;
    s32 flags_10;
    u8 pad_14[0x3C];
} MemoryCardPrivateStateEntry;

typedef struct MemoryCardPrivateStateFileInfo {
    s32 channel;
    s32 file_number;
    u8 pad_08[0x0C];
} MemoryCardPrivateStateFileInfo;

typedef struct MemoryCardPrivateStateData {
    u8 pad_00[0x01];
    u8 mode_01;
    u8 pad_02[0x264 - 0x02];
    s32 base_264;
} MemoryCardPrivateStateData;

typedef struct MemoryCardPrivateStateObject {
    u8 pad_00[0x24];
    MemoryCardPrivateStateData *data_24;
} MemoryCardPrivateStateObject;

extern void *card_work_areas[2];

extern s32 fn_802470A8(s32 channel);
extern s32 fn_80245960(s32 channel);
extern s32 fn_8024AE34(s32 channel, s32 file_number, void *stat);
extern void fn_80249C90(MemoryCardPrivateStateFileInfo *file_info);
extern void reset_button_track(void);
extern s32 fn_80249008(s32 channel);
extern void arena_free_list0_clone(void *payload);

/* The memory-card module's private state: the directory-entry buffer
 * (0x6C), the open file info, three further records of the unit and the two
 * per-channel entries, addressed from one section base in retail
 * (translation-unit-local objects). */
static u8 save_card_status[0x6C];
static MemoryCardPrivateStateFileInfo lbl_80308164;
static u8 save_file_name[0x20];
static u8 save_header_selection[0x0C];
static u8 card_transfer_descriptor[0x28];
static MemoryCardPrivateStateEntry card_channel_records[2];

/* Matching-only emission-order aid: the unit's earlier functions touch these
 * objects in address order before the entries this function uses first; the
 * function selector drops this helper's text. */
void *fn_801A3A10_state(s32 which)
{
    switch (which) {
    case 0:
        return save_card_status;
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

s32 memory_card_private_state(s32 channel, MemoryCardPrivateStateObject *object)
{
    s32 result;
    s32 status;
    MemoryCardPrivateStateEntry *entry = &card_channel_records[channel];

    entry->flags_10 = 0x6000;
    if (object->data_24->mode_01 == 0) {
        entry->flags_10 += 0x2000;
    }
    entry->offset_0C = fn_802470A8(channel) - object->data_24->base_264;
    result = fn_80245960(channel);
    if (result == 0) {
        if (object->data_24->mode_01 == 0) {
            do {
                result = fn_8024AE34(channel, lbl_80308164.file_number, save_card_status);
            } while (result == -1);
        }
        fn_80249C90(&lbl_80308164);
        if (card_work_areas[channel] != 0) {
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

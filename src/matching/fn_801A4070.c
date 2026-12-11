typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MemoryCardStartReadState {
    u8 pad_00[4];
    u8 channel_04;
    u8 pad_05[2];
    u8 slot_07;
    u8 pad_08[0x258 - 0x08];
    void *descriptor_258;
    u8 pad_25C[8];
    s32 transferred_264;
} MemoryCardStartReadState;

typedef struct MemoryCardStartReadObject {
    u8 pad_00[0x24];
    MemoryCardStartReadState *state_24;
} MemoryCardStartReadObject;

typedef struct MemoryCardStartReadFileInfo {
    s32 channel;
    s32 file_number;
    u8 pad_08[0x0C];
} MemoryCardStartReadFileInfo;

typedef struct MemoryCardStartReadDescriptor {
    void *buffer_00;
    char name_04[0x10];
    s32 mode_14;
    s32 channel_18;
    u8 pad_1C[0x0C];
} MemoryCardStartReadDescriptor;

typedef struct MemoryCardStartReadProgress {
    u8 pad_00[0x50];
} MemoryCardStartReadProgress;

__declspec(section ".sdata2") extern const char lbl_8034B6A0[];
extern const char lbl_802B4978[];

extern void fn_8025CB24(char *buffer, const char *format, ...);
extern void fn_8025F120(char *destination, const char *source);
extern void fn_8025F0B0(char *destination, const char *source);
extern void *arena_allocate_tracked(s32 size);
extern s32 memory_card_mount_and_check(u8 channel, s32 *status);
extern s32 fn_80249B18(u8 channel, char *path, MemoryCardStartReadFileInfo *file_info);
extern s32 fn_802470A8(u8 channel);
extern s32 fn_8024A324(MemoryCardStartReadFileInfo *file_info, void *buffer, s32 length, s32 offset,
                       s32 callback);

/* The memory-card module's private state (owned by the memory_card_private_state unit);
 * addressing it from one section base needs the objects to be
 * translation-unit-local here as in retail. */
static u8 lbl_803080F8[0x6C];
static MemoryCardStartReadFileInfo lbl_80308164;
static char lbl_80308178[0x20];
static u16 lbl_80308198[6];
static MemoryCardStartReadDescriptor card_transfer_descriptor;
static MemoryCardStartReadProgress lbl_803081CC[2];

/* Matching-only emission-order aid: the unit's earlier functions touch these
 * objects in address order; the function selector drops this helper's text. */
void *fn_801A4070_state(s32 which)
{
    switch (which) {
    case 0:
        return lbl_803080F8;
    case 1:
        return &lbl_80308164;
    case 2:
        return lbl_80308178;
    case 3:
        return lbl_80308198;
    case 4:
        return &card_transfer_descriptor;
    default:
        return lbl_803081CC;
    }
}

s32 memory_card_start_read(MemoryCardStartReadObject *object)
{
    s32 status;
    char suffix[12];

    object->state_24->descriptor_258 = 0;
    fn_8025CB24(suffix, lbl_8034B6A0, object->state_24->slot_07);
    fn_8025F120(lbl_80308178, lbl_802B4978);
    fn_8025F0B0(lbl_80308178, suffix);
    card_transfer_descriptor.mode_14 = 3;
    card_transfer_descriptor.channel_18 = object->state_24->channel_04;
    fn_8025F120(card_transfer_descriptor.name_04, lbl_80308178);
    card_transfer_descriptor.buffer_00 = arena_allocate_tracked(0x6000);
    object->state_24->descriptor_258 = &card_transfer_descriptor;
    if (memory_card_mount_and_check(object->state_24->channel_04, &status) == 0) {
        return 0;
    }
    do {
        status = fn_80249B18(object->state_24->channel_04, lbl_80308178, &lbl_80308164);
    } while (status == -1);
    if (status != 0) {
        return 0;
    }
    object->state_24->transferred_264 = fn_802470A8(object->state_24->channel_04);
    status = fn_8024A324(&lbl_80308164, card_transfer_descriptor.buffer_00, 0x6000, 0, 0);
    if (status != -1 && status != 0) {
        return 0;
    }
    return 1;
}

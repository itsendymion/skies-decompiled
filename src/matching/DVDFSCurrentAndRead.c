typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef struct FSTEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} FSTEntry;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *address;
    u32 currentTransferSize;
    u32 transferredSize;
    void *id;
    void (*callback)(s32 result, DVDCommandBlock *block);
    void *userData;
};

struct DVDFileInfo {
    DVDCommandBlock commandBlock;
    u32 startAddress;
    u32 length;
    DVDCallback callback;
};

extern FSTEntry *FstStart_803479E4;
extern char *FstStringStart_803479E8;
extern u32 lbl_803479F0;
__declspec(section ".sdata") extern const char lbl_803468A8[];
extern char lbl_802FAA70[];

extern s32 fn_8023A4B0(char *path);
extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern void fn_8023AC48(s32 result, DVDCommandBlock *block);
extern BOOL fn_8023C97C(DVDCommandBlock *block, void *address, s32 length,
                        s32 offset,
                        void (*callback)(s32, DVDCommandBlock *), s32 priority);

#define ENTRY_IS_DIR(entry)                                                    \
    ((FstStart_803479E4[(entry)].isDirAndStringOff & 0xFF000000) == 0 ? 0 : 1)
#define ENTRY_STRING_OFFSET(entry)                                             \
    (FstStart_803479E4[(entry)].isDirAndStringOff & 0x00FFFFFF)
#define ENTRY_PARENT(entry) (FstStart_803479E4[(entry)].parentOrPosition)

static inline u32 myStrncpy(char *destination, char *source, u32 maxLength)
{
    u32 remaining = maxLength;

    while (remaining > 0 && *source != 0) {
        *destination++ = *source++;
        remaining--;
    }

    return maxLength - remaining;
}

u32 fn_8023A904(u32 entry, char *path, u32 maxLength)
{
    char *name;
    u32 location;

    if (entry == 0) {
        return 0;
    }

    name = FstStringStart_803479E8 + ENTRY_STRING_OFFSET(entry);
    location = fn_8023A904(ENTRY_PARENT(entry), path, maxLength);
    if (location == maxLength) {
        return location;
    }

    path[location++] = '/';
    location +=
        myStrncpy(path + location, name, maxLength - location);
    return location;
}

static inline BOOL DVDConvertEntrynumToPath(s32 entryNumber, char *path,
                                             u32 maxLength)
{
    u32 location;

    location = fn_8023A904((u32)entryNumber, path, maxLength);
    if (location == maxLength) {
        path[maxLength - 1] = '\0';
        return 0;
    }

    if (ENTRY_IS_DIR(entryNumber)) {
        if (location == maxLength - 1) {
            path[location] = '\0';
            return 0;
        }
        path[location++] = '/';
    }

    path[location] = '\0';
    return 1;
}

BOOL fn_8023AA64(char *path, u32 maxLength)
{
    return DVDConvertEntrynumToPath((s32)lbl_803479F0, path, maxLength);
}

BOOL fn_8023AB28(char *directoryName)
{
    s32 entry;

    entry = fn_8023A4B0(directoryName);
    if (entry < 0 || ENTRY_IS_DIR(entry) == 0) {
        return 0;
    }

    lbl_803479F0 = (u32)entry;
    return 1;
}

BOOL fn_8023AB88(DVDFileInfo *fileInfo, void *address, s32 length, s32 offset,
                 DVDCallback callback, s32 priority)
{
    if (!(0 <= offset && offset < fileInfo->length)) {
        boot_report_fatal_error(lbl_803468A8, 742, lbl_802FAA70);
    }

    if (!(0 <= offset + length
          && offset + length < fileInfo->length + 0x20)) {
        boot_report_fatal_error(lbl_803468A8, 748, lbl_802FAA70);
    }

    fileInfo->callback = callback;
    fn_8023C97C(&fileInfo->commandBlock, address, length,
                (s32)(fileInfo->startAddress + offset), fn_8023AC48, priority);
    return 1;
}

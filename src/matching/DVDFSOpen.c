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
extern u32 MaxEntryNum_803479EC;
extern u32 lbl_803479F0;
extern u32 __DVDLongFileNameFlag;
extern char lbl_802FA970[];
__declspec(section ".sdata") extern const char lbl_803468A8[];
extern char lbl_802FAA38[];

extern s32 fn_8025BD6C(s32 character);
extern void boot_report_fatal_error(const char *file, s32 line, const char *format, ...);
extern BOOL fn_8023AA64(char *path, u32 maxLength);
extern void OSReport(const char *format, ...);

#define ENTRY_IS_DIR(entry)                                                    \
    ((FstStart_803479E4[(entry)].isDirAndStringOff & 0xFF000000) == 0 ? 0 : 1)
#define ENTRY_PARENT(entry) (FstStart_803479E4[(entry)].parentOrPosition)
#define ENTRY_NEXT(entry) (FstStart_803479E4[(entry)].nextEntryOrLength)
#define ENTRY_POSITION(entry) (FstStart_803479E4[(entry)].parentOrPosition)
#define ENTRY_LENGTH(entry) (FstStart_803479E4[(entry)].nextEntryOrLength)

static inline BOOL isSame(const char *path, const char *string)
{
    while (*string != '\0') {
        if (fn_8025BD6C(*path++) != fn_8025BD6C(*string++)) {
            return 0;
        }
    }

    if (*path == '/' || *path == '\0') {
        return 1;
    }

    return 0;
}

s32 fn_8023A4B0(char *pathPtr)
{
    const char *ptr;
    char *stringPtr;
    BOOL isDir;
    u32 length;
    u32 dirLookAt;
    u32 i;
    const char *origPathPtr = pathPtr;
    const char *extensionStart;
    BOOL illegal;
    BOOL extension;

    dirLookAt = lbl_803479F0;

    for (;;) {
        if (*pathPtr == '\0') {
            return (s32)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = FstStart_803479E4[dirLookAt].parentOrPosition;
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)FstStart_803479E4[dirLookAt].parentOrPosition;
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        if (__DVDLongFileNameFlag == 0) {
            extension = 0;
            illegal = 0;

            for (ptr = pathPtr; *ptr != '\0' && *ptr != '/'; ptr++) {
                if (*ptr == '.') {
                    if (ptr - pathPtr > 8 || extension == 1) {
                        illegal = 1;
                        break;
                    }
                    extension = 1;
                    extensionStart = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = 1;
                }
            }

            if (extension == 1 && ptr - extensionStart > 3) {
                illegal = 1;
            }

            if (illegal) {
                boot_report_fatal_error(lbl_803468A8, 379, lbl_802FA970, origPathPtr);
            }
        } else {
            for (ptr = pathPtr; *ptr != '\0' && *ptr != '/'; ptr++) {
            }
        }

        isDir = *ptr == '\0' ? 0 : 1;
        length = (u32)(ptr - pathPtr);
        ptr = pathPtr;

        for (i = dirLookAt + 1;
             i < FstStart_803479E4[dirLookAt].nextEntryOrLength;
             i = ENTRY_IS_DIR(i) ? ENTRY_NEXT(i) : i + 1) {
            if (!ENTRY_IS_DIR(i) && isDir == 1) {
                continue;
            }

            stringPtr =
                FstStringStart_803479E8
                + (FstStart_803479E4[i].isDirAndStringOff & 0x00FFFFFF);
            if (isSame(ptr, stringPtr) == 1) {
                goto nextHierarchy;
            }
        }

        return -1;

    nextHierarchy:
        if (!isDir) {
            return (s32)i;
        }

        dirLookAt = i;
        pathPtr += length + 1;
    }
}

BOOL fn_8023A7A4(s32 entryNumber, DVDFileInfo *fileInfo)
{
    if (entryNumber < 0 || entryNumber >= MaxEntryNum_803479EC
        || ENTRY_IS_DIR((u32)entryNumber)) {
        return 0;
    }

    fileInfo->startAddress = ENTRY_POSITION((u32)entryNumber);
    fileInfo->length = ENTRY_LENGTH((u32)entryNumber);
    fileInfo->callback = 0;
    fileInfo->commandBlock.state = 0;
    return 1;
}

BOOL fn_8023A818(char *fileName, DVDFileInfo *fileInfo)
{
    s32 entryNumber;
    char currentDirectory[128];
    entryNumber = fn_8023A4B0(fileName);
    if (entryNumber < 0) {
        fn_8023AA64(currentDirectory, sizeof(currentDirectory));
        OSReport(lbl_802FAA38, fileName, currentDirectory);
        return 0;
    }

    if (ENTRY_IS_DIR((u32)entryNumber)) {
        return 0;
    }

    fileInfo->startAddress = ENTRY_POSITION((u32)entryNumber);
    fileInfo->length = ENTRY_LENGTH((u32)entryNumber);
    fileInfo->callback = 0;
    fileInfo->commandBlock.state = 0;
    return 1;
}

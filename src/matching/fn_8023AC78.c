typedef signed int s32;
typedef unsigned int u32;

typedef struct DVDCommandBlock DVDCommandBlock;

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

typedef struct DVDFileInfo {
    DVDCommandBlock commandBlock;
    u32 startAddress;
    u32 length;
    void (*callback)(s32 result, struct DVDFileInfo *fileInfo);
} DVDFileInfo;

#define DVD_STATE_FATAL_ERROR   -1
#define DVD_STATE_END           0
#define DVD_STATE_BUSY          1
#define DVD_STATE_WAITING       2
#define DVD_STATE_COVER_CLOSED  3
#define DVD_STATE_NO_DISK       4
#define DVD_STATE_COVER_OPEN    5
#define DVD_STATE_WRONG_DISK    6
#define DVD_STATE_MOTOR_STOPPED 7
#define DVD_STATE_CANCELED      10
#define DVD_STATE_RETRY         11

volatile u32 DVD_DI_REGISTERS[] : 0xCC006000;

s32 fn_8023AC78(DVDFileInfo *fileInfo)
{
    s32 bytes;
    DVDCommandBlock *commandBlock;

    commandBlock = &fileInfo->commandBlock;

    switch (commandBlock->state) {
    case DVD_STATE_COVER_CLOSED:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_MOTOR_STOPPED:
    case DVD_STATE_CANCELED:
    case DVD_STATE_RETRY:
    case DVD_STATE_END:
        bytes = (s32)commandBlock->transferredSize;
        break;
    case DVD_STATE_WAITING:
        bytes = 0;
        break;
    case DVD_STATE_BUSY:
        bytes = (s32)(commandBlock->transferredSize
                      + (commandBlock->currentTransferSize
                         - DVD_DI_REGISTERS[6]));
        break;
    }

    return bytes;
}

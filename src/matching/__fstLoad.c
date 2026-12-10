typedef unsigned char u8;
typedef unsigned int u32;

typedef struct DVDCommandBlock {
    u8 _00[0x30];
} DVDCommandBlock;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[22];
} DVDDiskID;

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void* FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

typedef struct OSBootInfo {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void* arenaLo;
    void* arenaHi;
    void* FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

extern u8 bb2Buf_80318158[63];
extern DVDCommandBlock block_80318198;
extern DVDBB2* bb2_80347A54;
extern DVDDiskID* idTmp_80347A58;
extern void cb_8023D818(long, DVDCommandBlock*);
extern void* OSGetArenaHi(void);
extern void OSSetArenaHi(void*);
extern void DVDReset(void);
extern int DVDReadDiskID(DVDCommandBlock*, DVDDiskID*, void (*)(long, DVDCommandBlock*));
extern long DVDGetDriveStatus(void);
extern void* memcpy(void*, const void*, u32);
extern void OSReport(const char*, ...);

void __fstLoad(void) {
    OSBootInfo* bootInfo;
    DVDDiskID* id;
    u8 idTmpBuf[63];
    long state;
    void* arenaHi;

    arenaHi = OSGetArenaHi();
    bootInfo = (void*)0x80000000;
    idTmp_80347A58 = (void*)(((u32)idTmpBuf + 0x1F) & ~0x1F);
    bb2_80347A54 = (void*)(((u32)bb2Buf_80318158 + 0x1F) & ~0x1F);
    DVDReset();
    DVDReadDiskID(&block_80318198, idTmp_80347A58, cb_8023D818);
    while (1) {
        state = DVDGetDriveStatus();
        if (state == 0) {
            break;
        }
    }
    bootInfo->FSTLocation = bb2_80347A54->FSTAddress;
    bootInfo->FSTMaxLength = bb2_80347A54->FSTMaxLength;
    id = &bootInfo->DVDDiskID;
    memcpy(id, idTmp_80347A58, 0x20);
    OSReport("\n");
    OSReport("  Game Name ... %c%c%c%c\n", id->gameName[0], id->gameName[1], id->gameName[2], id->gameName[3]);
    OSReport("  Company ..... %c%c\n", id->company[0], id->company[1]);
    OSReport("  Disk # ...... %d\n", id->diskNumber);
    OSReport("  Game ver .... %d\n", id->gameVersion);
    OSReport("  Streaming ... %s\n", id->streaming == 0 ? "OFF" : "ON");
    OSReport("\n");
    OSSetArenaHi(bb2_80347A54->FSTAddress);
}

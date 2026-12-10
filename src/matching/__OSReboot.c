typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct OSContext {
    u8 bytes[0x2C8];
} OSContext;

typedef struct DVDCommandBlock {
    u8 pad_00[0x0C];
    s32 state;
    u8 pad_10[0x20];
} DVDCommandBlock;

typedef struct ApploaderHeader {
    char date[16];
    u32 entry;
    u32 size;
    u32 rebootSize;
    u32 reserved;
} ApploaderHeader;

extern void *SaveStart_80347948;
extern void *SaveEnd_8034794C;
extern volatile s32 Prepared_80347950;
extern ApploaderHeader Header_80317560 : 0x80317560;

extern u32 ResetCode_817FFFFC : 0x817FFFFC;
extern u32 ResetAux_817FFFF8 : 0x817FFFF8;
extern u8 RebootFlag_800030E2 : 0x800030E2;
extern void *BootRegionStart_812FDFF0 : 0x812FDFF0;
extern void *BootRegionEnd_812FDFEC : 0x812FDFEC;

extern s32 OSDisableInterrupts(void);
extern void OSEnableInterrupts(void);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void DVDInit(void);
extern void fn_8023CE08(s32 enabled);
extern void fn_8023D244(void (*callback)(s32, DVDCommandBlock *));
extern s32 fn_8023D160(void);
extern void fn_802364C4(u32 resetCode);
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void fn_8023CA58(DVDCommandBlock *block, void *addr, u32 length,
                        u32 offset, void *callback);
extern void ICInvalidateRange(void *addr, u32 length);
extern void ICFlashInvalidate(void);
extern void fn_80236160(void (*addr)(void));
extern void fn_80236170(s32 result, DVDCommandBlock *block);

static inline void ReadApploader(DVDCommandBlock *block, void *addr,
                                 u32 offset, u32 length)
{
    while (Prepared_80347950 == 0) {
    }

    fn_8023CA58(block, addr, length, offset + 0x2440, 0);

    for (;;) {
        switch (block->state) {
        case 0:
            return;
        case -1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            fn_802364C4(ResetCode_817FFFFC);
            break;
        case 1:
        default:
            break;
        }
    }
}

void __OSReboot(u32 resetCode, u32 bootDol)
{
    OSContext exceptionContext;
    DVDCommandBlock firstRead;
    DVDCommandBlock secondRead;
    u32 length;
    u32 offset;
    ApploaderHeader *header = &Header_80317560;

    (void)resetCode;
    (void)bootDol;
    OSDisableInterrupts();

    ResetCode_817FFFFC = 0;
    ResetAux_817FFFF8 = 0;
    RebootFlag_800030E2 = 1;
    BootRegionStart_812FDFF0 = SaveStart_80347948;
    BootRegionEnd_812FDFEC = SaveEnd_8034794C;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    DVDInit();
    fn_8023CE08(1);
    fn_8023D244(fn_80236170);

    if (!fn_8023D160()) {
        fn_802364C4(ResetCode_817FFFFC);
    }

    __OSMaskInterrupts(0xFFFFFFE0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();

    ReadApploader(&firstRead, header, 0, 0x20);

    offset = header->size + 0x20;
    length = (header->rebootSize + 0x1F) & ~0x1F;
    ReadApploader(&secondRead, (void *)0x81300000, offset, length);

    ICInvalidateRange((void *)0x81300000, length);
    OSDisableInterrupts();
    ICFlashInvalidate();
    fn_80236160((void (*)(void))0x81300000);
}

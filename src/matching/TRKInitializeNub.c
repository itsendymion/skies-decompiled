typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern s32 gTRKBigEndian[];
extern void *gTRKInputPendingPtr[];

extern void usr_put_initialize(void);
extern s32 TRKInitializeEventQueue(void);
extern s32 TRKInitializeMessageBuffers(void);
extern s32 TRKInitializeDispatcher(void);
extern s32 TRKInitializeIntDrivenUART(s32 arg0, s32 arg1, s32 arg2,
                                      void *input_pending_ptr);
extern void TRKTargetSetInputPendingPtr(void *input_pending_ptr);
extern s32 TRKInitializeSerialHandler(void);
extern s32 TRKInitializeTarget(void);

static inline s32 initializeEndian(void)
{
    u8 endian[4];
    s32 result = 0;

    gTRKBigEndian[0] = 1;
    endian[0] = 0x12;
    endian[1] = 0x34;
    endian[2] = 0x56;
    endian[3] = 0x78;

    if (*(u32 *)endian == 0x12345678) {
        gTRKBigEndian[0] = 1;
    } else if (*(u32 *)endian == 0x78563412) {
        gTRKBigEndian[0] = 0;
    } else {
        result = 1;
    }
    return result;
}

s32 TRKInitializeNub(void)
{
    s32 result;
    s32 resultTemp;

    result = initializeEndian();

    if (result == 0) {
        usr_put_initialize();
    }
    if (result == 0) {
        result = TRKInitializeEventQueue();
    }
    if (result == 0) {
        result = TRKInitializeMessageBuffers();
    }
    if (result == 0) {
        result = TRKInitializeDispatcher();
    }
    if (result == 0) {
        resultTemp = TRKInitializeIntDrivenUART(0xE100, 1, 0,
                                                &gTRKInputPendingPtr[0]);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr[0]);
        if (resultTemp != 0) {
            result = resultTemp;
        }
    }
    if (result == 0) {
        result = TRKInitializeSerialHandler();
    }
    if (result == 0) {
        result = TRKInitializeTarget();
    }
    return result;
}

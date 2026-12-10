typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct StopInfo {
    u32 pc;
    u32 instruction;
    u16 exceptionId;
} StopInfo;

typedef struct TRKExceptionStatus {
    StopInfo exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;

extern TRKExceptionStatus gTRKExceptionStatus_802FBDBC;
extern u8 gTRKCPUState[];

extern u32 fn_80259580(u32 address);
extern int fn_80259358(const void *address, u32 length, int access);
extern u32 fn_80257BEC(void);
extern void fn_80257BFC(
    void *destination, const void *source, u32 length,
    u32 destinationMsr, u32 sourceMsr);
extern void fn_80257AF8(u32 address, u32 length);

int fn_8025920C(
    void *data, u32 start, u32 *length, int accessOptions, int read)
{
    int error;
    u32 targetMsr;
    void *address;
    u32 trkMsr;
    TRKExceptionStatus savedException = gTRKExceptionStatus_802FBDBC;

    gTRKExceptionStatus_802FBDBC.exceptionDetected = 0;

    address = (void *)fn_80259580(start);
    error = fn_80259358(address, *length, read ? 0 : 1);

    if (error != 0) {
        *length = 0;
    } else {
        targetMsr = fn_80257BEC();
        trkMsr = targetMsr | (*(u32 *)(gTRKCPUState + 0x1F8) & 0x10);

        if (read) {
            fn_80257BFC(data, address, *length, targetMsr, trkMsr);
        } else {
            fn_80257BFC(address, data, *length, trkMsr, targetMsr);
            fn_80257AF8((u32)address, *length);
            if ((void *)start != address) {
                fn_80257AF8(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus_802FBDBC.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus_802FBDBC = savedException;
    return error;
}

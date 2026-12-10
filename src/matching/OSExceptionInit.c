typedef unsigned char u8;
typedef unsigned int u32;

typedef u8 OSException;
typedef void (*OSExceptionHandler)(OSException exception, void *context);

extern char lbl_802F93F8[];
extern u32 *BI2DebugFlag_803478E4;
extern OSExceptionHandler *OSExceptionTable_803478F4;

extern u8 __OSEVStart[];
extern u8 __OSEVEnd[];
extern u32 __OSEVSetNumber[];
extern u8 __OSDBINTSTART[];
extern u8 __OSDBINTEND[];
extern u8 __OSDBJUMPEND[];
extern u32 __DBVECTOR[];
extern void OSDefaultExceptionHandler(OSException exception, void *context);

extern int DBPrintf(const char *format, ...);
extern void *memcpy(void *dest, const void *src, u32 size);
extern void DCFlushRangeNoSync(void *address, u32 size);
extern void ICInvalidateRange(void *address, u32 size);
extern int __DBIsExceptionMarked(OSException exception);
extern OSExceptionHandler __OSSetExceptionHandler(OSException exception,
                                                  OSExceptionHandler handler);

void OSExceptionInit_80231FD4(void)
{
    u32 *exceptionLocation;
    u32 jumpSize;
    OSException exception;
    void *destAddr;
    char *stringBase;
    u32 *opCodeAddr;
    u32 oldOpCode;
    u8 *handlerStart;
    u32 handlerSize;

    stringBase = lbl_802F93F8;
    opCodeAddr = __OSEVSetNumber;
    oldOpCode = *opCodeAddr;
    handlerStart = __OSEVStart;
    handlerSize = (u32)(__OSEVEnd - __OSEVStart);

    destAddr = (void *)0x80000060;
    if (*(u32 *)destAddr == 0) {
        DBPrintf(stringBase + 0x170);
        memcpy(destAddr, __OSDBINTSTART,
               (u32)(__OSDBINTEND - __OSDBINTSTART));
        DCFlushRangeNoSync(destAddr,
                           (u32)(__OSDBINTEND - __OSDBINTSTART));
        __sync();
        ICInvalidateRange(destAddr,
                          (u32)(__OSDBINTEND - __OSDBINTSTART));
    }

    exceptionLocation = (u32 *)(stringBase + 0x134);
    jumpSize = (u32)(__OSDBJUMPEND - __OSDBINTEND);
    for (exception = 0; exception < 15;
         exceptionLocation++, exception++) {
        if (BI2DebugFlag_803478E4 && *BI2DebugFlag_803478E4 >= 2 &&
            __DBIsExceptionMarked(exception)) {
            DBPrintf(stringBase + 0x18C, exception);
            continue;
        }

        *opCodeAddr = oldOpCode | exception;

        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(stringBase + 0x1BC, exception);
            memcpy(__DBVECTOR, __OSDBINTEND, jumpSize);
        } else {
            u32 *ops = __DBVECTOR;
            int cb;

            for (cb = 0; cb < jumpSize; cb += sizeof(u32)) {
                *ops++ = 0x60000000;
            }
        }

        destAddr = (void *)(*exceptionLocation + 0x80000000);
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        __sync();
        ICInvalidateRange(destAddr, handlerSize);
    }

    OSExceptionTable_803478F4 = (OSExceptionHandler *)0x80003000;

    for (exception = 0; exception < 15; exception++) {
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    }

    *opCodeAddr = oldOpCode;
    DBPrintf(stringBase + 0x1EC);
}

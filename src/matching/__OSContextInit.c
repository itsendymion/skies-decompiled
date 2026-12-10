typedef unsigned char u8;

typedef struct OSContext OSContext;
typedef void (*OSExceptionHandler)(u8 exception, OSContext* context);

extern void OSSwitchFPUContext(u8 exception, OSContext* context);
extern OSExceptionHandler __OSSetExceptionHandler(u8 exception, OSExceptionHandler handler);
extern int DBPrintf(const char* format, ...);

OSContext* __OSFPUContext : 0x800000D8;

void __OSContextInit(void)
{
    __OSSetExceptionHandler(7, OSSwitchFPUContext);
    __OSFPUContext = 0;
    DBPrintf("FPU-unavailable handler installed\n");
}

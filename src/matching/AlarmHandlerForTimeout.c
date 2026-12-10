typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OSAlarm OSAlarm;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

typedef void (*DVDLowCallback)(u32 interrupt_type);

extern DVDLowCallback Callback_803479A0;

extern void __OSMaskInterrupts(u32 mask);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);

void AlarmHandlerForTimeout_802399DC(OSAlarm *alarm, OSContext *current_context) {
    OSContext context;
    DVDLowCallback callback;

    __OSMaskInterrupts(0x400);
    OSClearContext(&context);
    OSSetCurrentContext(&context);

    callback = Callback_803479A0;
    Callback_803479A0 = 0;
    if (callback != 0) {
        callback(0x10);
    }

    OSClearContext(&context);
    OSSetCurrentContext(current_context);
}

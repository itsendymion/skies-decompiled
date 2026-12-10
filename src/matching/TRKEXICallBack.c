typedef signed int s32;

extern void OSEnableScheduler(void);
extern void TRKLoadContext(void *context, s32 exception);

void TRKEXICallBack(s32 interrupt, void *context) {
    OSEnableScheduler();
    TRKLoadContext(context, 0x500);
}

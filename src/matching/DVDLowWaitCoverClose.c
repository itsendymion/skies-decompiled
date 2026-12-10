typedef unsigned int u32;
typedef void (*DVDLowCallback)(u32 interrupt_type);

extern DVDLowCallback Callback_803479A0;
extern volatile u32 WaitingCoverClose_803479B4;
extern volatile u32 StopAtNextInt_80347998;
extern volatile u32 DVDInterface[] : 0xCC006000;

u32 DVDLowWaitCoverClose(DVDLowCallback callback) {
    Callback_803479A0 = callback;
    WaitingCoverClose_803479B4 = 1;
    StopAtNextInt_80347998 = 0;
    DVDInterface[1] = 2;
    return 1;
}

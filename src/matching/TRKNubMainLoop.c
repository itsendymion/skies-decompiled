typedef unsigned char u8;

typedef struct TRKEvent {
    u8 eventType;
    char pad_1[3];
    int eventID;
    int msgBufID;
} TRKEvent;

extern u8 *gTRKInputPendingPtr;

int TRKGetNextEvent(TRKEvent *event);
void *TRKGetBuffer(int id);
void TRKDispatchMessage(void *buffer);
void TRKTargetInterrupt(TRKEvent *event);
int TRKTargetSupportRequest(void);
void TRKDestructEvent(TRKEvent *event);
void TRKGetInput(void);
int TRKTargetStopped(void);
void TRKTargetContinue(void);

void TRKNubMainLoop(void) {
    void *msg;
    TRKEvent event;
    int isShutdownRequested;
    int isNewInput;

    isShutdownRequested = 0;
    isNewInput = 0;
    while (isShutdownRequested == 0) {
        if (TRKGetNextEvent(&event) != 0) {
            isNewInput = 0;

            switch (event.eventType) {
            case 0:
                break;
            case 2:
                msg = TRKGetBuffer(event.msgBufID);
                TRKDispatchMessage(msg);
                break;
            case 1:
                isShutdownRequested = 1;
                break;
            case 3:
            case 4:
                TRKTargetInterrupt(&event);
                break;
            case 5:
                TRKTargetSupportRequest();
                break;
            }

            TRKDestructEvent(&event);
            continue;
        }

        if ((isNewInput == 0) || (*gTRKInputPendingPtr != 0)) {
            isNewInput = 1;
            TRKGetInput();
            continue;
        }

        if (TRKTargetStopped() == 0) {
            TRKTargetContinue();
        }
        isNewInput = 0;
    }
}

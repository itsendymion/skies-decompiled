typedef unsigned char u8;

typedef struct TRKEvent {
    u8 eventType;
    char pad_1[3];
    int eventID;
    int msgBufID;
} TRKEvent;

void fn_80254228(int bufferId);

void TRKDestructEvent(TRKEvent *event) {
    fn_80254228(event->msgBufID);
}

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_MessageBufferOverflow = 0x301,
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    TRKEvent_Shutdown = 1,
};

typedef struct TRKBuffer {
    u32 mutex;
    s32 isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct TRKEvent {
    u8 eventType;
    u8 padding[3];
    s32 eventID;
    s32 msgBufID;
} TRKEvent;

extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern void fn_80253468(TRKEvent *event, u8 type);
extern s32 fn_80253480(TRKEvent *event);
extern s32 lbl_8031AA48[];

inline s32 TRKAppendBuffer1_ui8(TRKBuffer *buffer, const u8 data)
{
    if (buffer->position >= 0x880) {
        return DS_MessageBufferOverflow;
    }

    buffer->data[buffer->position++] = data;
    buffer->length++;
    return DS_NoError;
}

static inline void TRKMessageIntoReply(
    TRKBuffer *buffer, u8 command, s32 replyError)
{
    fn_802541E8(buffer, 1);
    TRKAppendBuffer1_ui8(buffer, command);
    TRKAppendBuffer1_ui8(buffer, replyError);
}

inline s32 TRKSendACK(TRKBuffer *buffer)
{
    s32 error;
    s32 tries = 3;

    do {
        error = fn_802537EC(buffer);
        tries--;
    } while (error != DS_NoError && tries > 0);

    return error;
}

inline s32 TRKStandardACK(
    TRKBuffer *buffer, s32 command, s32 replyError)
{
    TRKMessageIntoReply(buffer, command, replyError);
    return TRKSendACK(buffer);
}

s32 fn_80256E24(TRKBuffer *buffer)
{
    s32 error = DS_NoError;
    TRKEvent event;

    lbl_8031AA48[0] = 0;
    if ((error = TRKStandardACK(
             buffer, DSMSG_ReplyACK, DSREPLY_NoError)) == DS_NoError) {
        fn_80253468(&event, TRKEvent_Shutdown);
        fn_80253480(&event);
    }

    return error;
}

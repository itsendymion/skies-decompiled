typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_MessageBufferOverflow = 0x301,
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_PacketSizeError = 2,
    DSREPLY_CWDSError = 3,
};

typedef struct TRKBuffer {
    u32 mutex;
    s32 isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_80254114(
    TRKBuffer *buffer, const void *data, u32 length);
extern s32 fn_8025896C(u8 mask[32]);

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

s32 fn_80256864(TRKBuffer *buffer)
{
    s32 error;
    u8 mask[32];

    if (buffer->length != 1) {
        TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    } else {
        TRKMessageIntoReply(
            buffer, DSMSG_ReplyACK, DSREPLY_NoError);
        error = fn_8025896C(mask);

        if (error == DS_NoError) {
            error = fn_80254114(buffer, mask, 32);
        }
        if (error == DS_NoError) {
            error = TRKAppendBuffer1_ui8(buffer, 2);
        }

        if (error != DS_NoError) {
            TRKStandardACK(
                buffer, DSMSG_ReplyACK, DSREPLY_CWDSError);
        } else {
            TRKSendACK(buffer);
        }
    }
}

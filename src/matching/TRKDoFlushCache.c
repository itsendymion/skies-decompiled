typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_UnsupportedError = 0x703,
    DS_MessageBufferOverflow = 0x301,
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_PacketSizeError = 2,
    DSREPLY_CWDSError = 3,
    DSREPLY_UnsupportedOptionError = 0x12,
    DSREPLY_InvalidMemoryRange = 0x13,
};

typedef struct TRKBuffer {
    u32 mutex;
    s32 isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern s32 fn_802541B8(TRKBuffer *buffer, u32 position);
extern s32 fn_80253DB8(TRKBuffer *buffer, u8 *data);
extern s32 fn_80253C38(TRKBuffer *buffer, u32 *data);
extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_802581E4(
    u8 options, void *rangeStart, void *rangeEnd);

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

s32 fn_80255210(TRKBuffer *buffer)
{
    s32 error;
    s32 replyError;
    u32 rangeStart;
    u32 rangeEnd;
    u8 command;
    u8 options;

    if (buffer->length != 10) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
        return error;
    }

    fn_802541B8(buffer, DSREPLY_NoError);
    error = fn_80253DB8(buffer, &command);
    if (error == DS_NoError) {
        error = fn_80253DB8(buffer, &options);
    }
    if (error == DS_NoError) {
        error = fn_80253C38(buffer, &rangeStart);
    }
    if (error == DS_NoError) {
        error = fn_80253C38(buffer, &rangeEnd);
    }

    if (rangeStart > rangeEnd) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_InvalidMemoryRange);
        return error;
    }

    if (error == DS_NoError) {
        error = fn_802581E4(
            options, (void *)rangeStart, (void *)rangeEnd);
    }

    if (error == DS_NoError) {
        TRKMessageIntoReply(
            buffer, DSMSG_ReplyACK, DSREPLY_NoError);
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_UnsupportedError:
            replyError = DSREPLY_UnsupportedOptionError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }

        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, replyError);
    } else {
        error = TRKSendACK(buffer);
    }

    return error;
}

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_MessageBufferOverflow = 0x301,
};

enum {
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_Error = 1,
    DSREPLY_OSError = 0x20,
    DSREPLY_InvalidProcessID = 0x21,
    DSREPLY_InvalidThreadID = 0x22,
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
extern s32 fn_802581AC(void);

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

s32 fn_80254A8C(TRKBuffer *buffer)
{
    s32 replyError;

    switch (fn_802581AC()) {
    case DS_NoError:
        replyError = DSREPLY_NoError;
        break;
    case DS_InvalidProcessID:
        replyError = DSREPLY_InvalidProcessID;
        break;
    case DS_InvalidThreadID:
        replyError = DSREPLY_InvalidThreadID;
        break;
    case DS_OSError:
        replyError = DSREPLY_OSError;
        break;
    default:
        replyError = DSREPLY_Error;
        break;
    }

    return TRKStandardACK(buffer, DSMSG_ReplyACK, replyError);
}

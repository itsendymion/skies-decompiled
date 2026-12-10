typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_InvalidRegister = 0x701,
    DS_CWDSException = 0x702,
    DS_UnsupportedError = 0x703,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_MessageBufferOverflow = 0x301,
    DS_MessageBufferReadError = 0x302,
};

enum {
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_PacketSizeError = 2,
    DSREPLY_CWDSError = 3,
    DSREPLY_UnsupportedOptionError = 0x12,
    DSREPLY_InvalidRegisterRange = 0x14,
    DSREPLY_CWDSException = 0x15,
    DSREPLY_OSError = 0x20,
    DSREPLY_InvalidProcessID = 0x21,
    DSREPLY_InvalidThreadID = 0x22,
};

enum {
    DSREG_Default = 0,
    DSREG_FP = 1,
    DSREG_Extended1 = 2,
    DSREG_Extended2 = 3,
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
extern s32 fn_80253D00(TRKBuffer *buffer, u16 *data);
extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_80259118(
    u16 first, u16 last, TRKBuffer *buffer, u32 *length, s32 read);
extern s32 fn_80258FDC(
    u16 first, u16 last, TRKBuffer *buffer, u32 *length, s32 read);
extern s32 fn_80258E6C(
    u16 first, u16 last, TRKBuffer *buffer, u32 *length, s32 read);
extern s32 fn_80258A34(
    u16 first, u16 last, TRKBuffer *buffer, u32 *length, s32 read);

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

s32 fn_80255508(TRKBuffer *buffer)
{
    s32 error;
    s32 replyError;
    s32 options;
    u32 registerDataLength;
    u16 firstRegister;
    u16 lastRegister;
    u8 command;
    u8 messageOptions;

    if (buffer->length <= 6) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
        return error;
    }

    fn_802541B8(buffer, DSREPLY_NoError);
    error = fn_80253DB8(buffer, &command);
    if (error == DS_NoError) {
        error = fn_80253DB8(buffer, &messageOptions);
    }
    if (error == DS_NoError) {
        error = fn_80253D00(buffer, &firstRegister);
    }
    if (error == DS_NoError) {
        error = fn_80253D00(buffer, &lastRegister);
    }

    if (firstRegister > lastRegister) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_InvalidRegisterRange);
        return error;
    }

    options = messageOptions;
    switch (options) {
    case DSREG_Default:
        error = fn_80259118(
            firstRegister, lastRegister, buffer,
            &registerDataLength, 0);
        break;
    case DSREG_FP:
        error = fn_80258FDC(
            firstRegister, lastRegister, buffer,
            &registerDataLength, 0);
        break;
    case DSREG_Extended1:
        error = fn_80258E6C(
            firstRegister, lastRegister, buffer,
            &registerDataLength, 0);
        break;
    case DSREG_Extended2:
        error = fn_80258A34(
            firstRegister, lastRegister, buffer,
            &registerDataLength, 0);
        break;
    default:
        error = DS_UnsupportedError;
        break;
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
        case DS_InvalidRegister:
            replyError = DSREPLY_InvalidRegisterRange;
            break;
        case DS_MessageBufferReadError:
            replyError = DSREPLY_PacketSizeError;
            break;
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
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

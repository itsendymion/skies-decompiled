typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_InvalidMemory = 0x700,
    DS_CWDSException = 0x702,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_MessageBufferOverflow = 0x301,
};

enum {
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_PacketSizeError = 2,
    DSREPLY_CWDSError = 3,
    DSREPLY_ParameterError = 0x11,
    DSREPLY_UnsupportedOptionError = 0x12,
    DSREPLY_InvalidMemoryRange = 0x13,
    DSREPLY_CWDSException = 0x15,
    DSREPLY_OSError = 0x20,
    DSREPLY_InvalidProcessID = 0x21,
    DSREPLY_InvalidThreadID = 0x22,
};

typedef enum DSMemoryAccessOptions {
    MEMACCESS_UserMemory = 0,
    MEMACCESS_DebuggerMemory = 1,
} DSMemoryAccessOptions;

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
extern s32 fn_80253C38(TRKBuffer *buffer, u32 *data);
extern s32 fn_80254088(TRKBuffer *buffer, void *data, u32 length);
extern s32 fn_80254034(TRKBuffer *buffer, u16 data);
extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_8025920C(
    void *data, u32 start, u32 *length,
    DSMemoryAccessOptions memorySpace, s32 read);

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

s32 fn_80255C9C(TRKBuffer *buffer)
{
    s32 error;
    s32 replyError;
    u8 temporaryBuffer[0x800];
    u32 start;
    u32 length;
    u16 messageLength;
    u8 command;
    u8 options;

    if (buffer->length <= 8) {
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
        error = fn_80253D00(buffer, &messageLength);
    }
    if (error == DS_NoError) {
        error = fn_80253C38(buffer, &start);
    }

    if (options & 2) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_UnsupportedOptionError);
        return error;
    }

    if (buffer->length != messageLength + 8 || messageLength > 0x800) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_ParameterError);
    } else {
        if (error == DS_NoError) {
            length = messageLength;
            error = fn_80254088(buffer, temporaryBuffer, length);
            if (error == DS_NoError) {
                error = fn_8025920C(
                    temporaryBuffer, start, &length,
                    (options & 8) ?
                        MEMACCESS_UserMemory : MEMACCESS_DebuggerMemory,
                    0);
            }
            messageLength = length;
        }

        if (error == DS_NoError) {
            TRKMessageIntoReply(
                buffer, DSMSG_ReplyACK, DSREPLY_NoError);
        }
        if (error == DS_NoError) {
            error = fn_80254034(buffer, messageLength);
        }

        if (error != DS_NoError) {
            switch (error) {
            case DS_CWDSException:
                replyError = DSREPLY_CWDSException;
                break;
            case DS_InvalidMemory:
                replyError = DSREPLY_InvalidMemoryRange;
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
    }

    return error;
}

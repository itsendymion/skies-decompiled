typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

enum {
    DS_NoError = 0,
    DS_MessageBufferOverflow = 0x301,
};

enum {
    DSMSG_ReplyACK = 0x80,
    DSREPLY_NoError = 0,
    DSREPLY_PacketSizeError = 2,
    DSREPLY_ParameterError = 0x11,
    DSREPLY_UnsupportedOptionError = 0x12,
    DSREPLY_NotStopped = 0x16,
};

enum {
    DSSTEP_IntoCount = 0,
    DSSTEP_IntoRange = 1,
    DSSTEP_OverCount = 0x10,
    DSSTEP_OverRange = 0x11,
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
extern u32 fn_80258428(void);
extern s32 fn_802584B4(u8 count, s32 stepOver);
extern s32 fn_80258438(u32 rangeStart, u32 rangeEnd, s32 stepOver);
extern s32 TRKTargetStopped(void);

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

s32 fn_80254B8C(TRKBuffer *buffer)
{
    s32 error;
    u32 rangeStart;
    u32 rangeEnd;
    u32 pc;
    u8 command;
    u8 options;
    u8 count;

    if (buffer->length < 3) {
        return TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    fn_802541B8(buffer, DSREPLY_NoError);

    error = fn_80253DB8(buffer, &command);
    if (error == DS_NoError) {
        error = fn_80253DB8(buffer, &options);
    }

    switch (options) {
    case DSSTEP_IntoCount:
    case DSSTEP_OverCount:
        if (error == DS_NoError) {
            fn_80253DB8(buffer, &count);
        }
        if (count >= 1) {
            break;
        }
        return TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_ParameterError);
    case DSSTEP_IntoRange:
    case DSSTEP_OverRange:
        if (buffer->length != 10) {
            return TRKStandardACK(
                buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
        }

        if (error == DS_NoError) {
            error = fn_80253C38(buffer, &rangeStart);
        }
        if (error == DS_NoError) {
            error = fn_80253C38(buffer, &rangeEnd);
        }

        pc = fn_80258428();
        if (pc >= rangeStart && pc <= rangeEnd) {
            break;
        }
        return TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_ParameterError);
    default:
        return TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_UnsupportedOptionError);
    }

    if (!TRKTargetStopped()) {
        return TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_NotStopped);
    } else {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_NoError);
        if (error == DS_NoError) {
            switch (options) {
            case DSSTEP_IntoCount:
            case DSSTEP_OverCount:
                error = fn_802584B4(
                    count, options == DSSTEP_OverCount);
                break;
            case DSSTEP_IntoRange:
            case DSSTEP_OverRange:
                error = fn_80258438(
                    rangeStart, rangeEnd, options == DSSTEP_OverRange);
                break;
            }
        }

        return error;
    }
}

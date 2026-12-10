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

typedef struct DSCPUType {
    u8 cpuMajor;
    u8 cpuMinor;
    u8 bigEndian;
    u8 defaultTypeSize;
    u8 fpTypeSize;
    u8 extended1TypeSize;
    u8 extended2TypeSize;
} DSCPUType;

extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern s32 fn_8025890C(DSCPUType *cpuType);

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

s32 fn_802564CC(TRKBuffer *buffer)
{
    s32 error;
    DSCPUType cpuType;

    if (buffer->length != 1) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
        return error;
    }

    TRKMessageIntoReply(buffer, DSMSG_ReplyACK, DSREPLY_NoError);

    error = fn_8025890C(&cpuType);

    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, cpuType.cpuMajor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, cpuType.cpuMinor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, cpuType.bigEndian);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(
            buffer, cpuType.defaultTypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, cpuType.fpTypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(
            buffer, cpuType.extended1TypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(
            buffer, cpuType.extended2TypeSize);
    }

    if (error != DS_NoError) {
        error = TRKStandardACK(
            buffer, DSMSG_ReplyACK, DSREPLY_CWDSError);
    } else {
        error = TRKSendACK(buffer);
    }

    return error;
}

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
    DSREPLY_Error = 1,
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
extern s32 fn_802541E8(TRKBuffer *buffer, s32 keepData);
extern s32 fn_802537EC(TRKBuffer *buffer);
extern void fn_80259E8C(u8 value);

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

s32 fn_802548E8(TRKBuffer *buffer)
{
    s32 error;
    u8 command = 0;
    u8 option = 0;
    u8 value = 0;

    fn_802541B8(buffer, 0);
    error = fn_80253DB8(buffer, &command);
    if (error == DS_NoError) {
        error = fn_80253DB8(buffer, &option);
    }
    if (error == DS_NoError) {
        error = fn_80253DB8(buffer, &value);
    }

    if (error != DS_NoError) {
        TRKStandardACK(buffer, DSMSG_ReplyACK, DSREPLY_Error);
    } else if (option == 1) {
        fn_80259E8C(value);
    }

    return TRKStandardACK(buffer, DSMSG_ReplyACK, DSREPLY_NoError);
}

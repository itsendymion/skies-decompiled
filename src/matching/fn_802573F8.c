typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef u32 size_t;

enum {
    DS_NoError = 0,
    DS_MessageBufferOverflow = 0x301,
    DSMSG_OpenFile = 0xD2,
};

typedef enum DSIOResult {
    DS_IONoError = 0,
    DS_IOError = 1,
    DS_IOEOF = 2,
} DSIOResult;

typedef struct TRKBuffer {
    u32 mutex;
    s32 isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern s32 fn_802542B8(s32 *bufferId, TRKBuffer **buffer);
extern s32 fn_80254034(TRKBuffer *buffer, u16 data);
extern s32 fn_80253EE0(TRKBuffer *buffer, const u8 *data, s32 count);
extern s32 fn_802575A0(
    TRKBuffer *messageBuffer, s32 *bufferId,
    u32 minimumLength, u32 retryCount, s32 useTimeout);
extern TRKBuffer *TRKGetBuffer(s32 bufferId);
extern s32 fn_802541B8(TRKBuffer *buffer, u32 position);
extern s32 fn_80253DB8(TRKBuffer *buffer, u8 *data);
extern s32 fn_80253C38(TRKBuffer *buffer, u32 *data);
extern void fn_80254228(s32 bufferId);
extern size_t strlen(const char *string);

inline s32 TRKAppendBuffer1_ui8(TRKBuffer *buffer, u8 data)
{
    if (buffer->position >= 0x880) {
        return DS_MessageBufferOverflow;
    }

    buffer->data[buffer->position++] = data;
    buffer->length++;
    return DS_NoError;
}

s32 fn_802573F8(
    const char *path, u8 mode, u32 *fileHandle, DSIOResult *ioResult)
{
    s32 error;
    s32 replyBufferId;
    s32 bufferId;
    TRKBuffer *buffer;
    TRKBuffer *replyBuffer;

    *fileHandle = 0;
    error = fn_802542B8(&bufferId, &buffer);
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, DSMSG_OpenFile);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(buffer, mode);
    }
    if (error == DS_NoError) {
        error = fn_80254034(buffer, (u16)(strlen(path) + 1));
    }
    if (error == DS_NoError) {
        error = fn_80253EE0(buffer, (const u8 *)path, strlen(path) + 1);
    }
    if (error == DS_NoError) {
        *ioResult = DS_IONoError;
        error = fn_802575A0(buffer, &replyBufferId, 7, 3, 0);
        if (error == DS_NoError) {
            replyBuffer = TRKGetBuffer(replyBufferId);
            fn_802541B8(replyBuffer, 2);
        }
        if (error == DS_NoError) {
            error = fn_80253DB8(replyBuffer, (u8 *)ioResult);
        }
        if (error == DS_NoError) {
            error = fn_80253C38(replyBuffer, fileHandle);
        }
        fn_80254228(replyBufferId);
    }
    fn_80254228(bufferId);
    return error;
}

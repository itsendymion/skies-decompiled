typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern int fn_802542B8(int *outBufferId, TRKBuffer **outBuffer);
extern void fn_80254228(int bufferId);
extern TRKBuffer *TRKGetBuffer(int bufferId);
extern int fn_802541B8(TRKBuffer *buffer, u32 position);
extern int fn_80253FD0(TRKBuffer *buffer, u32 value);
extern int fn_80253DB8(TRKBuffer *buffer, u8 *value);
extern int fn_80253C38(TRKBuffer *buffer, u32 *value);
extern int fn_802575A0(TRKBuffer *msg, int *outBufferId, int arg2, int arg3, int arg4);

static inline int append_byte(TRKBuffer *buffer, u8 value) {
    int result;

    if (buffer->position >= 0x880) {
        result = 0x301;
    } else {
        buffer->data[buffer->position++] = value;
        buffer->length++;
        result = 0;
    }
    return result;
}

int fn_80257148(u32 arg0, u32 *outValue, u8 value, u8 *outByte) {
    int replyBufferId;
    int bufferId;
    TRKBuffer *msg;
    TRKBuffer *reply;
    int err;

    err = fn_802542B8(&bufferId, &msg);
    if (err == 0) {
        int appendErr;

        appendErr = append_byte(msg, 0xD4);
        err = appendErr;
    }

    if (err == 0) {
        err = fn_80253FD0(msg, arg0);
    }

    if (err == 0) {
        err = fn_80253FD0(msg, *outValue);
    }

    if (err == 0) {
        int appendErr;

        appendErr = append_byte(msg, value);
        err = appendErr;
    }

    if (err == 0) {
        *outByte = 0;
        err = fn_802575A0(msg, &replyBufferId, 3, 3, 0);
        if (err == 0) {
            reply = TRKGetBuffer(replyBufferId);
            fn_802541B8(reply, 2);
        }

        if (err == 0) {
            err = fn_80253DB8(reply, outByte);
        }

        if (err == 0) {
            err = fn_80253C38(reply, outValue);
        } else {
            *outValue = -1;
        }

        fn_80254228(replyBufferId);
    }

    fn_80254228(bufferId);
    return err;
}

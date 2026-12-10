typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct AppendState {
    TRKBuffer *buffer;
    int append_status;
} AppendState;

extern int fn_802542B8(int *outBufferId, TRKBuffer **outBuffer);
extern void fn_80254228(int bufferId);
extern int fn_802575A0(TRKBuffer *msg, int *outBufferId, int arg2, int arg3,
                       int arg4);
extern int fn_80258520(TRKBuffer *msg);
extern int fn_802585CC(TRKBuffer *msg);

int fn_80257A20(u8 value) {
    int replyBufferId;
    int bufferId;
    TRKBuffer *msg;
    int err;

    err = fn_802542B8(&bufferId, &msg);
    if (err == 0) {
        AppendState append;

        append.buffer = msg;
        if (append.buffer->position >= 0x880) {
            append.append_status = 0x301;
        } else {
            append.buffer->data[append.buffer->position++] = value;
            append.buffer->length++;
            append.append_status = 0;
        }

        if (append.append_status == 0) {
            if (value == 0x90) {
                fn_802585CC(msg);
            } else {
                fn_80258520(msg);
            }
        }

        err = fn_802575A0(msg, &replyBufferId, 2, 3, 1);
        if (err == 0) {
            fn_80254228(replyBufferId);
        }
        fn_80254228(bufferId);
    }

    return err;
}

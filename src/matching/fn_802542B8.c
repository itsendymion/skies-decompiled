typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    int state;
    u32 length;
    u32 position;
    char data[0x880];
} TRKBuffer;

extern TRKBuffer lbl_80319078[];
extern char lbl_802D9FE0[];

void fn_80257A10(TRKBuffer *buffer);
void fn_80257A08(TRKBuffer *buffer);
void fn_802547C4(char *message);

int fn_802542B8(int *outBufferId, TRKBuffer **outBuffer) {
    TRKBuffer *buffer;
    int result = 0x300;
    int bufferId;

    *outBuffer = 0;
    for (bufferId = 0; bufferId < 3; bufferId++) {
        buffer = 0;

        if (bufferId >= 0 && bufferId < 3) {
            buffer = &lbl_80319078[bufferId];
        }

        fn_80257A10(buffer);
        if (buffer->state == 0) {
            buffer->length = 0;
            result = 0;
            buffer->position = 0;
            buffer->state = 1;
            *outBuffer = buffer;
            *outBufferId = bufferId;
            bufferId = 3;
        }
        fn_80257A08(buffer);
    }

    if (result == 0x300) {
        fn_802547C4(lbl_802D9FE0);
    }

    return result;
}

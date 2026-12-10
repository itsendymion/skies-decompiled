typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    char data[0x880];
} TRKBuffer;

extern TRKBuffer lbl_80319078[];

void fn_80257A18(TRKBuffer *buffer);
void fn_80257A10(TRKBuffer *buffer);
void fn_80257A08(TRKBuffer *buffer);

int TRKInitializeMessageBuffers(void) {
    int bufferId;
    TRKBuffer *buffer;

    for (bufferId = 0; bufferId < 3; bufferId++) {
        buffer = &lbl_80319078[bufferId];
        fn_80257A18(buffer);
        fn_80257A10(buffer);
        buffer->state = 0;
        fn_80257A08(buffer);
    }

    return 0;
}

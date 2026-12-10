typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[8];
    u32 length;
    u32 position;
    char data[0x880];
} TRKBuffer;

void *fn_800033A8(void *dest, int value, unsigned long n);

void fn_802541E8(TRKBuffer *buffer, int keepData) {
    buffer->length = 0;
    buffer->position = 0;

    if ((keepData & 0xff) == 0) {
        fn_800033A8(buffer->data, 0, sizeof(buffer->data));
    }
}

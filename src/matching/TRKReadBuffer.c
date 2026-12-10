typedef signed int DSError;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKBuffer {
    u32 mutex;
    int isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern void *fn_800033D8(void *destination, const void *source, u32 length);

DSError fn_80254088(TRKBuffer *buffer, void *data, u32 length) {
    DSError error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        error = 0x302;
        length = bytesLeft;
    }

    fn_800033D8(data, buffer->data + buffer->position, length);
    buffer->position += length;
    return error;
}

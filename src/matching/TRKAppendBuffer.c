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

DSError fn_80254114(TRKBuffer *buffer, const void *data, u32 length) {
    DSError error = 0;
    u32 bytesLeft;

    if (length == 0) {
        return 0;
    }

    bytesLeft = sizeof(buffer->data) - buffer->position;
    if (bytesLeft < length) {
        error = 0x301;
        length = bytesLeft;
    }

    if (length == 1) {
        buffer->data[buffer->position] = ((const u8 *)data)[0];
    } else {
        fn_800033D8(buffer->data + buffer->position, data, length);
    }

    buffer->position += length;
    buffer->length = buffer->position;
    return error;
}

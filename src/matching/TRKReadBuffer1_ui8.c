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

extern void *fn_800033D8(void *destination, const void *source,
                         unsigned long length);

DSError fn_80253DB8(TRKBuffer *buffer, u8 *data)
{
    DSError error;
    unsigned int bytesLeft;
    unsigned long length;

    error = 0;
    length = 1;
    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        error = 0x302;
        length = bytesLeft;
    }

    fn_800033D8(data, buffer->data + buffer->position, length);
    buffer->position += length;
    return error;
}

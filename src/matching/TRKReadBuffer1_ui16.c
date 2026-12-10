typedef signed int DSError;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TRKBuffer {
    u32 mutex;
    int isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

extern int gTRKBigEndian;
extern void *fn_800033D8(void *destination, const void *source,
                         unsigned long length);

DSError fn_80253D00(TRKBuffer *buffer, u16 *data)
{
    DSError error;
    unsigned long length;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];
    unsigned int bytesLeft;

    if (gTRKBigEndian) {
        bigEndianData = (u8 *)data;
    } else {
        bigEndianData = swapBuffer;
    }

    error = 0;
    length = sizeof(*data);
    bytesLeft = buffer->length - buffer->position;
    if (length > bytesLeft) {
        error = 0x302;
        length = bytesLeft;
    }

    fn_800033D8(bigEndianData, buffer->data + buffer->position, length);
    buffer->position += length;

    if (!gTRKBigEndian && error == 0) {
        byteData = (u8 *)data;
        byteData[0] = bigEndianData[1];
        byteData[1] = bigEndianData[0];
    }

    return error;
}

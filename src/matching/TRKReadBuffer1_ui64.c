typedef signed int DSError;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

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

inline DSError TRKReadBuffer(TRKBuffer *buffer, void *data,
                            unsigned long length)
{
    DSError error;
    unsigned int bytesLeft;

    error = 0;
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

DSError fn_80253B50(TRKBuffer *buffer, u64 *data)
{
    u8 *bigEndianData;
    DSError error;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *)data;
    } else {
        bigEndianData = swapBuffer;
    }

    error = TRKReadBuffer(buffer, (void *)bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && error == 0) {
        byteData = (u8 *)data;
        byteData[0] = bigEndianData[7];
        byteData[1] = bigEndianData[6];
        byteData[2] = bigEndianData[5];
        byteData[3] = bigEndianData[4];
        byteData[4] = bigEndianData[3];
        byteData[5] = bigEndianData[2];
        byteData[6] = bigEndianData[1];
        byteData[7] = bigEndianData[0];
    }

    return error;
}

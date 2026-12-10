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

inline DSError TRKReadBuffer1_ui8(TRKBuffer *buffer, u8 *data)
{
    unsigned long length;
    DSError error;
    unsigned int bytesLeft;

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

DSError fn_80253AB8(TRKBuffer *buffer, u8 *data, int count)
{
    DSError error;
    int i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = TRKReadBuffer1_ui8(buffer, &data[i]);
    }

    return error;
}

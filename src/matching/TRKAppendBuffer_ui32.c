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

extern int gTRKBigEndian;
extern DSError fn_80254114(TRKBuffer *buffer, const void *data, u32 length);

static inline DSError AppendBuffer1_ui32(TRKBuffer *buffer, const u32 data) {
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *)&data;
    } else {
        byteData = (u8 *)&data;
        bigEndianData = swapBuffer;

        bigEndianData[0] = byteData[3];
        bigEndianData[1] = byteData[2];
        bigEndianData[2] = byteData[1];
        bigEndianData[3] = byteData[0];
    }

    return fn_80254114(buffer, bigEndianData, sizeof(data));
}

DSError fn_80253E38(TRKBuffer *buffer, const u32 *data, int count) {
    DSError error;
    int i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = AppendBuffer1_ui32(buffer, data[i]);
    }

    return error;
}

typedef signed int DSError;
typedef unsigned char u8;
typedef unsigned short u16;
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
extern DSError fn_80254114(TRKBuffer *buffer, const void *data, u32 length);

inline DSError TRKAppendBuffer1_ui8(TRKBuffer *buffer, const u8 data) {
    if (buffer->position >= sizeof(buffer->data)) {
        return 0x301;
    }

    buffer->data[buffer->position++] = data;
    buffer->length++;
    return 0;
}

DSError fn_80253EE0(TRKBuffer *buffer, const u8 *data, int count) {
    DSError error;
    int i;

    for (i = 0, error = 0; error == 0 && i < count; i++) {
        error = TRKAppendBuffer1_ui8(buffer, data[i]);
    }

    return error;
}

DSError fn_80253F48(TRKBuffer *buffer, const u64 data) {
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *)&data;
    } else {
        byteData = (u8 *)&data;
        bigEndianData = swapBuffer;

        bigEndianData[0] = byteData[7];
        bigEndianData[1] = byteData[6];
        bigEndianData[2] = byteData[5];
        bigEndianData[3] = byteData[4];
        bigEndianData[4] = byteData[3];
        bigEndianData[5] = byteData[2];
        bigEndianData[6] = byteData[1];
        bigEndianData[7] = byteData[0];
    }

    return fn_80254114(buffer, bigEndianData, sizeof(data));
}

DSError fn_80253FD0(TRKBuffer *buffer, const u32 data) {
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

DSError fn_80254034(TRKBuffer *buffer, const u16 data) {
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *)&data;
    } else {
        byteData = (u8 *)&data;
        bigEndianData = swapBuffer;

        bigEndianData[0] = byteData[1];
        bigEndianData[1] = byteData[0];
    }

    return fn_80254114(buffer, bigEndianData, sizeof(data));
}

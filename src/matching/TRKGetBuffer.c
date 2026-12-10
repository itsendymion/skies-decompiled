typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    char data[0x880];
} TRKBuffer;

extern TRKBuffer lbl_80319078[];

TRKBuffer *TRKGetBuffer(int bufferId) {
    TRKBuffer *buffer = 0;

    if (bufferId >= 0 && bufferId < 3) {
        buffer = &lbl_80319078[bufferId];
    }

    return buffer;
}

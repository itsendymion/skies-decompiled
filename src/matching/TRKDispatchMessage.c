typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKBuffer TRKBuffer;
typedef struct DispatchEntry {
    int (*fn)(TRKBuffer *buffer);
} DispatchEntry;

extern DispatchEntry lbl_802FBCF0[];
extern u32 lbl_8031AA40[];

int fn_802541B8(TRKBuffer *buffer, u32 position);
int fn_80253DB8(TRKBuffer *buffer, u8 *value);

int TRKDispatchMessage(TRKBuffer *buffer) {
    int result = 0x500;
    u8 command;

    fn_802541B8(buffer, 0);
    fn_80253DB8(buffer, &command);
    command &= 0xFF;
    if (command < lbl_8031AA40[0]) {
        result = lbl_802FBCF0[command].fn(buffer);
    }

    return result;
}

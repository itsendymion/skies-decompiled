typedef unsigned char u8;

typedef struct {
    int field_0;
    int field_4;
    u8 field_8;
    char pad_9[3];
    int field_C;
    int field_10;
} TRKSerialHandlerState;

extern TRKSerialHandlerState lbl_8031AA2C;

int TRKInitializeSerialHandler(void) {
    lbl_8031AA2C.field_0 = -1;
    lbl_8031AA2C.field_8 = 0;
    lbl_8031AA2C.field_C = 0;
    return 0;
}

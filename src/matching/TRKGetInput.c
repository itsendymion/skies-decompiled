typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    char data[0x880];
} TRKBuffer;

typedef struct {
    u8 field_0;
    char pad_1[3];
    int field_4;
    int field_8;
} TRKEvent;

extern int lbl_8031AA2C[];

int fn_80254508(void);
TRKBuffer *TRKGetBuffer(int bufferId);
int fn_802541B8(TRKBuffer *buffer, u32 position);
int fn_80253DB8(TRKBuffer *buffer, u8 *value);
void fn_80253468(TRKEvent *event, u8 type);
int fn_80253480(TRKEvent *event);
void fn_80254228(int bufferId);

void TRKGetInput(void) {
    TRKBuffer *buffer;
    int bufferId;
    u8 command;
    TRKEvent event;

    bufferId = fn_80254508();
    if (bufferId != -1) {
        buffer = TRKGetBuffer(bufferId);
        fn_802541B8(buffer, 0);
        fn_80253DB8(buffer, &command);
        if (command < 0x80) {
            fn_80253468(&event, 2);
            event.field_8 = bufferId;
            lbl_8031AA2C[0] = -1;
            fn_80253480(&event);
        } else {
            fn_80254228(bufferId);
        }
    }
}

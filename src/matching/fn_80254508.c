typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct TRKBuffer {
    char pad[4];
    u32 state;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct TRKSerialHandlerState {
    int bufferId;
    TRKBuffer *buffer;
    u8 state;
    char pad_9[3];
    int escape;
    u8 checksum;
} TRKSerialHandlerState;

extern TRKSerialHandlerState lbl_8031AA2C;

extern int fn_80259AAC(s8 *value);
extern int fn_802542B8(int *outBufferId, TRKBuffer **outBuffer);
extern void fn_80254228(int bufferId);
extern int fn_80257074(TRKBuffer *buffer, int value, int length);

static inline int test_packet_size(TRKBuffer *buffer) {
    if (buffer->length < 2) {
        fn_80257074(buffer, 0xff, 2);
        if (lbl_8031AA2C.bufferId != -1) {
            fn_80254228(lbl_8031AA2C.bufferId);
            lbl_8031AA2C.bufferId = -1;
        }
        lbl_8031AA2C.buffer = 0;
        lbl_8031AA2C.state = 0;
        return 0;
    }
    buffer->position = 0;
    buffer->length--;
    return 1;
}

static inline int append_byte(TRKBuffer *buffer, u8 value) {
    int result;

    if (buffer->position >= 0x880) {
        result = 0x301;
    } else {
        buffer->data[buffer->position++] = value;
        buffer->length++;
        result = 0;
    }
    return result;
}

int fn_80254508(void) {
    s32 result;
    s32 readResult;
    s8 value;
    s32 bufferId;

    result = 0;
    readResult = fn_80259AAC(&value);
    while (readResult == 0 && result == 0) {
        if (lbl_8031AA2C.state != 2) {
            lbl_8031AA2C.escape = 0;
        }
        switch (lbl_8031AA2C.state) {
        case 0:
            if (value == 0x7e) {
                result = fn_802542B8(&lbl_8031AA2C.bufferId,
                                     &lbl_8031AA2C.buffer);
                lbl_8031AA2C.checksum = 0;
                lbl_8031AA2C.state = 1;
            }
            break;
        case 1:
            if (value == 0x7e) {
                break;
            }
            lbl_8031AA2C.state = 2;
            /* fall through */
        case 2:
            if (value == 0x7e) {
                if (lbl_8031AA2C.escape) {
                    fn_80257074(lbl_8031AA2C.buffer, 0xff, 4);
                    if (lbl_8031AA2C.bufferId != -1) {
                        fn_80254228(lbl_8031AA2C.bufferId);
                        lbl_8031AA2C.bufferId = -1;
                    }
                    lbl_8031AA2C.buffer = 0;
                    lbl_8031AA2C.state = 0;
                    break;
                }
                if (test_packet_size(lbl_8031AA2C.buffer)) {
                    bufferId = lbl_8031AA2C.bufferId;
                    lbl_8031AA2C.bufferId = -1;
                    lbl_8031AA2C.buffer = 0;
                    lbl_8031AA2C.state = 0;
                    return bufferId;
                }
                lbl_8031AA2C.state = 0;
            } else {
                if (lbl_8031AA2C.escape) {
                    value ^= 0x20;
                    lbl_8031AA2C.escape = 0;
                } else if (value == 0x7d) {
                    lbl_8031AA2C.escape = 1;
                    break;
                }
                result = append_byte(lbl_8031AA2C.buffer, value);
                lbl_8031AA2C.checksum += value;
            }
            break;
        case 3:
            if (value == 0x7e) {
                if (lbl_8031AA2C.bufferId != -1) {
                    fn_80254228(lbl_8031AA2C.bufferId);
                    lbl_8031AA2C.bufferId = -1;
                }
                lbl_8031AA2C.buffer = 0;
                lbl_8031AA2C.state = 0;
            }
            break;
        }
        readResult = fn_80259AAC(&value);
    }
    return -1;
}

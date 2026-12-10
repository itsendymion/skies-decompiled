typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef s32 DSError;
typedef s32 UARTError;

typedef struct TRKMessage {
    u8 reserved[8];
    u32 length;
    u32 position;
    u8 data[4];
} TRKMessage;

extern UARTError fn_80259B9C(s8 byte);
extern UARTError fn_80259BC4(void);

DSError fn_802537EC(TRKMessage *message) {
    u8 checksum;
    u8 byte;
    u8 checksum_byte;
    s32 error;
    s32 index;

    checksum = 0;
    for (index = 0; index < message->length; index++) {
        checksum = checksum + message->data[index];
    }
    checksum = checksum ^ 0xFF;

    error = fn_80259B9C(0x7E);
    if (error == 0) {
        for (index = 0; index < message->length; index++) {
            byte = message->data[index];
            if (byte == 0x7E || byte == 0x7D) {
                error = fn_80259B9C(0x7D);
                byte ^= 0x20;
                if (error != 0) {
                    break;
                }
            }
            error = fn_80259B9C(byte);
            if (error != 0) {
                break;
            }
        }
    }

    if (error == 0) {
        checksum_byte = checksum;
        for (index = 0; index < 1; index++) {
            if (checksum_byte == 0x7E || checksum_byte == 0x7D) {
                error = fn_80259B9C(0x7D);
                checksum_byte ^= 0x20;
                if (error != 0) {
                    break;
                }
            }
            error = fn_80259B9C(checksum_byte);
            if (error != 0) {
                break;
            }
        }
    }

    if (error == 0) {
        error = fn_80259B9C(0x7E);
    }
    if (error == 0) {
        error = fn_80259BC4();
    }
    return error;
}

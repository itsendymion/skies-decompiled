typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct TRKExceptionStatus {
    u32 pc;
    u32 instruction;
    u16 exception_id;
    u8 padding[2];
    u8 in_trk;
    u8 exception_detected;
} TRKExceptionStatus;

extern TRKExceptionStatus gTRKExceptionStatus_802FBDBC;
extern u32 gTRKCPUState[];

extern int fn_802539C8(void *buffer, u32 *data, u32 count);
extern int fn_80253E38(void *buffer, u32 *data, u32 count);

int fn_80259118(u32 first_register, u32 last_register, void *buffer,
                u32 *register_storage_size, s32 read) {
    TRKExceptionStatus saved_exception;
    u32 *data;
    u32 count;
    int error;

    if (last_register > 0x24) {
        return 0x701;
    }

    saved_exception = gTRKExceptionStatus_802FBDBC;
    gTRKExceptionStatus_802FBDBC.exception_detected = 0;

    data = gTRKCPUState + first_register;
    count = last_register - first_register + 1;
    *register_storage_size = count * sizeof(u32);

    if (read) {
        error = fn_80253E38(buffer, data, count);
    } else {
        error = fn_802539C8(buffer, data, count);
    }

    if (gTRKExceptionStatus_802FBDBC.exception_detected) {
        *register_storage_size = 0;
        error = 0x702;
    }

    gTRKExceptionStatus_802FBDBC = saved_exception;
    return error;
}

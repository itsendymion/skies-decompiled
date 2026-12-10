typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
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

extern u32 fn_80257BEC(void);
extern void fn_80257BF4(u32 msr);
extern int fn_80257F90(void *value, u32 reg, s32 read);
extern int fn_80253F48(void *buffer, u64 value);
extern int fn_80253B50(void *buffer, u64 *value);

int fn_80258FDC(u32 first_register, u32 last_register, void *buffer,
                u32 *register_storage_size, s32 read) {
    int error;
    u32 current;
    u64 value;
    TRKExceptionStatus saved_exception;

    if (last_register > 33) {
        return 0x701;
    }

    saved_exception = gTRKExceptionStatus_802FBDBC;
    gTRKExceptionStatus_802FBDBC.exception_detected = 0;

    fn_80257BF4(fn_80257BEC() | 0x2000);

    current = first_register;
    *register_storage_size = 0;
    error = 0;

    while (current <= last_register && error == 0) {
        if (read) {
            error = fn_80257F90(&value, current, read);
            error = fn_80253F48(buffer, value);
        } else {
            error = fn_80253B50(buffer, &value);
            error = fn_80257F90(&value, current, read);
        }

        *register_storage_size += sizeof(u64);
        current++;
    }

    if (gTRKExceptionStatus_802FBDBC.exception_detected) {
        error = 0x702;
        *register_storage_size = 0;
    }

    gTRKExceptionStatus_802FBDBC = saved_exception;
    return error;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct TRKExceptionStatus {
    u32 pc;
    u32 instruction;
    u16 exception_id;
    u8 padding[2];
    u8 in_trk;
    u8 exception_detected;
} TRKExceptionStatus;

typedef void (*AccessFunction)(void *, void *);

extern TRKExceptionStatus gTRKExceptionStatus_802FBDBC;
extern u8 lbl_8031AFBC[];

extern void fn_80257AF8(u32 address, u32 size);
extern int fn_80253B50(void *buffer, u64 *value);
extern int fn_80253F48(void *buffer, u64 value);

#define ACCESS_NOP 0x60000000U
#define ACCESS_BLR 0x4E800020U
#define ACCESS_PSQ_ST(reg, base) (0xF0000000U | ((reg) << 21) | ((base) << 16))
#define ACCESS_PSQ_L(reg, base) (0xE0000000U | ((reg) << 21) | ((base) << 16))
#define ACCESS_STW(src, base) (0x90000000U | ((src) << 21) | ((base) << 16))
#define ACCESS_LWZ(dst, base) (0x80000000U | ((dst) << 21) | ((base) << 16))
#define ACCESS_MFSPR(dst, spr) \
    (0x7C0002A6U | ((dst) << 21) | (((spr) & 0x1F) << 16) | (((spr) & 0x3E0) << 6))
#define ACCESS_MTSPR(spr, src) \
    (0x7C0003A6U | ((src) << 21) | (((spr) & 0x1F) << 16) | (((spr) & 0x3E0) << 6))

extern inline int access_special_register(void *value, u32 *instructions, int read) {
    AccessFunction access;

    (void)read;
    instructions[9] = ACCESS_BLR;
    fn_80257AF8((u32)instructions, sizeof(u32) * 10);
    access = (AccessFunction)instructions;
    access(value, lbl_8031AFBC);
    return 0;
}

extern inline int access_spr(void *value, u32 spr, int read) {
    u32 instructions[10] = {
        ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP,
        ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP
    };

    if (read) {
        instructions[0] = ACCESS_MFSPR(4, spr);
        instructions[1] = ACCESS_STW(4, 3);
    } else {
        instructions[0] = ACCESS_LWZ(4, 3);
        instructions[1] = ACCESS_MTSPR(spr, 4);
    }

    return access_special_register(value, instructions, read);
}

extern inline int access_paired_single(void *value, u32 reg, int read) {
    u32 instructions[10] = {
        ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP,
        ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP, ACCESS_NOP
    };

    if (read) {
        instructions[0] = ACCESS_PSQ_ST(reg, 3);
    } else {
        instructions[0] = ACCESS_PSQ_L(reg, 3);
    }

    return access_special_register(value, instructions, read);
}

int fn_80258A34(u32 first_register, u32 last_register, void *buffer,
                u32 *register_storage_size, int read) {
    TRKExceptionStatus saved_exception;
    u32 current;
    u32 value0[1];
    u32 value[2];
    int error;

    if (last_register > 0x1F) {
        return 0x701;
    }

    saved_exception = gTRKExceptionStatus_802FBDBC;
    gTRKExceptionStatus_802FBDBC.exception_detected = 0;

    access_spr(value0, 920, 1);
    value0[0] |= 0xA0000000;
    access_spr(value0, 920, 0);

    value0[0] = 0;
    access_spr(value0, 912, 0);

    *register_storage_size = 0;
    error = 0;

    for (current = first_register;
         current <= last_register && error == 0;
         current++, *register_storage_size += sizeof(u64)) {
        if (read) {
            error = access_paired_single(value, current, read);
            error = fn_80253F48(buffer, *(u64 *)value);
        } else {
            error = fn_80253B50(buffer, (u64 *)value);
            error = access_paired_single(value, current, read);
        }
    }

    if (gTRKExceptionStatus_802FBDBC.exception_detected) {
        *register_storage_size = 0;
        error = 0x702;
    }

    gTRKExceptionStatus_802FBDBC = saved_exception;
    return error;
}

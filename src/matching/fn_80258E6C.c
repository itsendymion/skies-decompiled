typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct TRKExceptionStatus {
    u32 pc;
    u32 instruction;
    unsigned short exception_id;
    u8 padding[2];
    u8 in_trk;
    u8 exception_detected;
} TRKExceptionStatus;

typedef struct Extended1_PPC {
    u32 padding_00[16];
    u32 TBL;
    u32 TBU;
    u32 padding_48[34];
    u32 DEC;
} Extended1_PPC;

typedef struct ProcessorState_PPC {
    u8 padding_000[0x1A8];
    Extended1_PPC Extended1;
} ProcessorState_PPC;

typedef struct ProcessorRestoreFlags_PPC {
    u8 TBR;
    u8 DEC;
    u8 padding[7];
} ProcessorRestoreFlags_PPC;

extern TRKExceptionStatus gTRKExceptionStatus_802FBDBC;
extern ProcessorRestoreFlags_PPC gTRKRestoreFlags;
extern ProcessorState_PPC gTRKCPUState;

extern int fn_802539C8(void *buffer, u32 *data, u32 count);
extern int fn_80253E38(void *buffer, u32 *data, u32 count);

int fn_80258E6C(u32 first_register, u32 last_register, void *buffer,
                u32 *register_storage_size, s32 read) {
    TRKExceptionStatus saved_exception;
    int error;
    u32 *data;
    int count;

    if (last_register > 0x60) {
        return 0x701;
    }

    saved_exception = gTRKExceptionStatus_802FBDBC;
    gTRKExceptionStatus_802FBDBC.exception_detected = 0;

    *register_storage_size = 0;

    if (first_register <= last_register) {
        data = (u32 *)&gTRKCPUState.Extended1 + first_register;
        count = last_register - first_register + 1;
        *register_storage_size += count * sizeof(u32);

        if (read) {
            error = fn_80253E38(buffer, data, count);
        } else {
            if (data <= &gTRKCPUState.Extended1.TBU &&
                data + count - 1 >= &gTRKCPUState.Extended1.TBL) {
                gTRKRestoreFlags.TBR = 1;
            }

            if (data <= &gTRKCPUState.Extended1.DEC &&
                data + count - 1 >= &gTRKCPUState.Extended1.DEC) {
                gTRKRestoreFlags.DEC = 1;
            }
            error = fn_802539C8(buffer, data, count);
        }
    }
    if (gTRKExceptionStatus_802FBDBC.exception_detected) {
        *register_storage_size = 0;
        error = 0x702;
    }

    gTRKExceptionStatus_802FBDBC = saved_exception;
    return error;
}

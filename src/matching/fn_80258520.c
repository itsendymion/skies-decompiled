typedef unsigned short u16;
typedef unsigned int u32;

extern u32 gTRKExceptionStatus[];

extern int fn_80253FD0(void *msg, u32 value);
extern int fn_80254034(void *msg, u16 value);
extern int fn_8025920C(u32 *out, u32 address, u32 *size, int unused, int flag);

int fn_80258520(void *msg) {
    u32 value;
    u32 size;
    int err;

    err = fn_80253FD0(msg, gTRKExceptionStatus[0]);
    if (err == 0) {
        size = 4;
        err = fn_8025920C(&value, gTRKExceptionStatus[0], &size, 0, 1);
        if (err == 0 && size != 4) {
            err = 0x700;
        }
    }

    if (err == 0) {
        err = fn_80253FD0(msg, value);
    }

    if (err == 0) {
        err = fn_80254034(msg, *(u16 *)((unsigned char *)gTRKExceptionStatus + 8));
    }

    return err;
}

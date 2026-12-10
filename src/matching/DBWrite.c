typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

extern volatile u32 __EXIRegs[] : 0xCC006800;
extern unsigned char lbl_803469C0;

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32 enabled);
extern BOOL fn_80263038(u32 command, const void *data, s32 length);
extern BOOL fn_8026329C(void *data, s32 length, u32 write);

static inline BOOL DBGEXISelect(u32 value) {
    u32 regs = __EXIRegs[10];
    regs &= 0x405;
    regs |= 0x80 | (value << 4);
    __EXIRegs[10] = regs;
    return 1;
}

static inline BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return 1;
}

static inline BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1) {
    }
    return 1;
}

static inline BOOL DBGReadStatus(void *status) {
    BOOL error = 0;
    u32 value;

    if (!DBGEXISelect(4)) {
        return 0;
    }

    value = 0x40000000;
    error |= !fn_8026329C(&value, 2, 1);
    error |= !DBGEXISync();
    error |= !fn_8026329C(status, 4, 0);
    error |= !DBGEXISync();
    error |= !DBGEXIDeselect();

    return !error;
}

static inline BOOL DBGWriteMailbox(u32 input) {
    BOOL error = 0;
    u32 value;

    if (!DBGEXISelect(4)) {
        return 0;
    }

    value = (input & 0x1FFFFFFF) | 0xC0000000;
    error |= !fn_8026329C(&value, 4, 1);
    error |= !DBGEXISync();
    error |= !DBGEXIDeselect();

    return !error;
}

int DBWrite(const void *data, u32 size) {
    u32 value;
    u32 busyFlag;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    do {
        DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    ++lbl_803469C0;

    value = ((lbl_803469C0 & 1) ? 0x1000 : 0);
    while (!fn_80263038(value | 0x1C000, data, (size + 3) & ~3U)) {
    }

    do {
        DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    value = (lbl_803469C0 << 16) | 0x1F000000 | size;
    while (!DBGWriteMailbox(value)) {
    }

    do {
        while (!DBGReadStatus(&busyFlag)) {
        }
    } while (busyFlag & 2);

    OSRestoreInterrupts(enabled);
    return 0;
}

typedef signed int BOOL;
typedef signed int s32;
typedef unsigned int u32;

enum {
    FALSE = 0,
    TRUE = 1,
};

volatile u32 __EXIRegs[16] : 0xCC006800;

inline static BOOL DBGEXISelect(u32 device) {
    u32 control = __EXIRegs[10];
    control &= 0x405;
    control |= 0x80 | (device << 4);
    __EXIRegs[10] = control;
    return TRUE;
}

inline static BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return TRUE;
}

inline static BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1) {
    }
    return TRUE;
}

extern BOOL fn_8026329C(void* data, s32 byteSize, u32 write);

BOOL fn_80262F8C(void* status) {
    BOOL error = FALSE;
    u32 command;

    if (!DBGEXISelect(4)) {
        return FALSE;
    }

    command = 0x40000000;
    error |= !fn_8026329C(&command, 2, 1);
    error |= !DBGEXISync();
    error |= !fn_8026329C(status, sizeof(status), 0);
    error |= !DBGEXISync();
    error |= !DBGEXIDeselect();

    return !error;
}

BOOL fn_80263038(u32 address, u32* data, s32 byteSize) {
    BOOL error = FALSE;
    u32* current = data;
    u32 command;
    u32 value;

    if (!DBGEXISelect(4)) {
        return FALSE;
    }

    command = ((address & 0x1FFFC) << 8) | 0xA0000000;
    error = !fn_8026329C(&command, sizeof(command), 1);
    error |= !DBGEXISync();

    while (byteSize != 0) {
        value = *current++;
        error |= !fn_8026329C(&value, sizeof(value), 1);
        error |= !DBGEXISync();

        byteSize -= 4;
        if (byteSize < 0) {
            byteSize = 0;
        }
    }

    error |= !DBGEXIDeselect();
    return !error;
}

BOOL fn_80263114(u32 address, u32* data, s32 byteSize) {
    BOOL error = FALSE;
    u32* current = data;
    u32 command;
    u32 value;

    if (!DBGEXISelect(4)) {
        return FALSE;
    }

    command = ((address << 8) & 0x1FFFC00) | 0x20000000;
    error |= !fn_8026329C(&command, sizeof(command), 1);
    error |= !DBGEXISync();

    while (byteSize != 0) {
        error |= !fn_8026329C(&value, sizeof(value), 0);
        error |= !DBGEXISync();
        *current++ = value;

        byteSize -= 4;
        if (byteSize < 0) {
            byteSize = 0;
        }
    }

    error |= !DBGEXIDeselect();
    return !error;
}

BOOL fn_802631F0(void* mailbox) {
    BOOL error = FALSE;
    u32 command;

    if (!DBGEXISelect(4)) {
        return FALSE;
    }

    command = 0x60000000;
    error |= !fn_8026329C(&command, 2, 1);
    error |= !DBGEXISync();
    error |= !fn_8026329C(mailbox, sizeof(mailbox), 0);
    error |= !DBGEXISync();
    error |= !DBGEXIDeselect();

    return !error;
}

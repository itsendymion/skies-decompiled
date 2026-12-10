typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct DefaultRegisters {
    u32 GPR[32];
    u32 PC;
    u32 LR;
    u32 CR;
    u32 CTR;
    u32 XER;
} DefaultRegisters;

typedef struct FloatRegisters {
    u64 FPR[32];
} FloatRegisters;

typedef struct ProcessorState {
    DefaultRegisters Default;
    FloatRegisters Float;
} ProcessorState;

extern ProcessorState gTRKCPUState;

extern int fn_80253FD0(void *buffer, u32 value);
extern int fn_80254034(void *buffer, u16 value);
extern int fn_80253F48(void *buffer, u64 value);
extern int fn_8025920C(
    u32 *value, u32 address, u32 *size, int memorySpace, int read);

int fn_802585CC(void *buffer) {
    int error;
    u32 instruction;
    int i;

    error = fn_80253FD0(buffer, gTRKCPUState.Default.PC);
    if (error == 0) {
        u32 size = 4;

        error = fn_8025920C(
            &instruction, gTRKCPUState.Default.PC, &size, 0, 1);
        if (error == 0 && size != 4) {
            error = 0x700;
        }
    }
    if (error == 0) {
        error = fn_80253FD0(buffer, instruction);
    }
    if (error == 0) {
        error = fn_80254034(
            buffer, (u16)*(u32 *)((u8 *)&gTRKCPUState + 0x2F8));
    }

    if (error == 0) {
        for (i = 0; i < 32; i++) {
            error = fn_80253FD0(
                buffer, (u16)gTRKCPUState.Default.GPR[i]);
        }
        for (i = 0; i < 32; i++) {
            error = fn_80253F48(
                buffer, (u16)gTRKCPUState.Float.FPR[i]);
        }
    }

    return error;
}

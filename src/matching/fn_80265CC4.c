typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SIRegs {
    u8 _pad0[0x38];
    u32 status;
} SIRegs;

extern volatile SIRegs SiRegs : 0xCC006400;

void fn_80265CC4(void) {
    SiRegs.status = 0x80000000;
}

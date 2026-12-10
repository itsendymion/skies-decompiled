volatile unsigned char ResetBootFlag_800030E2 : 0x800030E2;
volatile unsigned int PIRegisters_CC003000[16] : 0xCC003000;

unsigned int OSGetResetCode(void) {
    if (ResetBootFlag_800030E2 != 0) {
        return 0x80000000;
    }

    return (PIRegisters_CC003000[9] & ~7U) >> 3;
}

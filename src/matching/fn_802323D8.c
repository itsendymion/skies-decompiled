volatile unsigned int DIRegisters_CC006000[16] : 0xCC006000;

unsigned int fn_802323D8(void) {
    return DIRegisters_CC006000[9] & 0xFF;
}

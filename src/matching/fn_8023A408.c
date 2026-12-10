extern int StopAtNextInt_80347998;
extern void* Callback_803479A0;
extern volatile unsigned int DIRegs[2] : 0xCC006000;
extern int lbl_803479B8;

int fn_8023A408(void) {
    StopAtNextInt_80347998 = 1;
    lbl_803479B8 = 1;
    return 1;
}

void* fn_8023A41C(void) {
    void* callback;

    DIRegs[1] = 0;
    callback = Callback_803479A0;
    Callback_803479A0 = 0;
    return callback;
}

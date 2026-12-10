typedef struct DVDCommandBlock {
    char _00[0xC];
    int state;
} DVDCommandBlock;

extern DVDCommandBlock* executing_80347A00;
extern int lbl_80347A34;

extern void __DVDStoreErrorCode(unsigned int code);
extern void DVDReset(void);
extern void cbForStateError_8023AED4(unsigned int result);
extern void fn_8023B760(DVDCommandBlock* block);
extern void fn_8023B090(unsigned int result);
extern void fn_8023A064(void (*callback)(unsigned int));

void fn_8023B6EC(unsigned int result) {
    if (result == 0x10) {
        executing_80347A00->state = -1;
        __DVDStoreErrorCode(0x1234568);
        DVDReset();
        cbForStateError_8023AED4(0);
    } else if (result & 1) {
        lbl_80347A34 = 0;
        fn_8023B760(executing_80347A00);
    } else {
        fn_8023A064(fn_8023B090);
    }
}

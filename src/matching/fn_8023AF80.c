extern void __DVDStoreErrorCode(unsigned int code);
extern void DVDReset(void);
extern void cbForStateError_8023AED4(unsigned int result);

void fn_8023AF80(void) {
    __DVDStoreErrorCode(0x1234568);
    DVDReset();
    cbForStateError_8023AED4(0);
}

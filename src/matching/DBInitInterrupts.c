typedef unsigned int u32;

extern void (*lbl_80347C24)(void);

extern void __OSMaskInterrupts(u32 mask);
extern void __OSSetInterruptHandler(signed int interrupt, void (*handler)(void));
extern void __OSUnmaskInterrupts(u32 mask);
extern void fn_80262F10(void);
extern void fn_80262F50(void);

void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    lbl_80347C24 = fn_80262F50;
    __OSSetInterruptHandler(0x19, fn_80262F10);
    __OSUnmaskInterrupts(0x40);
}

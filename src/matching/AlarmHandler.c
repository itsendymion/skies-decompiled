typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_803180C0[];
extern void *executing_80347A00;
extern void (*lbl_80347A44)(void *command);

extern void DVDReset(void);
extern void DCInvalidateRange(void *address, u32 length);
extern void fn_8023BB9C(void *command);

void AlarmHandler_8023BA8C(void *alarm, void *context) {
    DVDReset();
    DCInvalidateRange(lbl_803180C0, 0x20);
    lbl_80347A44 = fn_8023BB9C;
    fn_8023BB9C(executing_80347A00);
}

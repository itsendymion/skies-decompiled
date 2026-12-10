typedef unsigned int u32;

extern volatile u32 DVDInterface[] : 0xCC006000;
extern u32 ResetRequired_80347A38;
extern u32 ResumeFromHere_80347A28;
extern void DVDLowReset(void);

void DVDReset(void) {
    DVDLowReset();
    DVDInterface[0] = 0x2A;
    DVDInterface[1] = DVDInterface[1];
    ResetRequired_80347A38 = 0;
    ResumeFromHere_80347A28 = 0;
}

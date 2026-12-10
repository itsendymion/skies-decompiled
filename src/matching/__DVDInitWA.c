typedef unsigned int u32;

extern u32 NextCommandNumber_803479DC;
extern int CommandList_80317FD0[];
extern void __DVDLowSetWAType(u32 type, u32 location);
extern void OSInitAlarm(void);

void __DVDInitWA(void) {
    NextCommandNumber_803479DC = 0;
    CommandList_80317FD0[0] = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}

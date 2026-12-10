typedef unsigned int u32;

extern u32 PPCMfhid0(void);
extern void fn_802319F8(u32 value);

void PPCDisableSpeculation(void) {
    fn_802319F8(PPCMfhid0() | 0x200);
}

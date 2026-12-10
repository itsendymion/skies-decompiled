typedef unsigned int u32;

extern unsigned char BB2_803180A0[0x20];

void fn_8023B8AC(void);
void fn_80239BDC(void *buffer, u32 length, u32 offset, void (*callback)(void));

void fn_8023B760(void) {
    fn_80239BDC(BB2_803180A0, 0x20, 0x420, fn_8023B8AC);
}

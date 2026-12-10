typedef signed int s32;
typedef unsigned int u32;

extern u32 lbl_803167F0[];
extern void *memset(void *dest, int value, unsigned long count);

void storage_screen_clear_record(void) {
    memset(lbl_803167F0, 0, 0x20);
    lbl_803167F0[1] = (u32)-1;
}

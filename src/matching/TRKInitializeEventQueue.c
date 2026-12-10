typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_80319048[];
extern void fn_80257A18(void *queue);
extern void fn_80257A10(void *queue);
extern void fn_80257A08(void *queue);

int TRKInitializeEventQueue(void) {
    fn_80257A18(lbl_80319048);
    fn_80257A10(lbl_80319048);
    *(u32 *)(lbl_80319048 + 4) = 0;
    *(u32 *)(lbl_80319048 + 8) = 0;
    *(u32 *)(lbl_80319048 + 0x24) = 0x100;
    fn_80257A08(lbl_80319048);
    return 0;
}

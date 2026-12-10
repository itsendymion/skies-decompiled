typedef unsigned short u16;
typedef unsigned int u32;

extern u16 lbl_80347D74;
extern u32 lbl_80347D78;
extern u32 lbl_80347E00;

extern u32 fn_80285490(void);
extern void fn_8027CDF4(void *arg0, u32 arg1);
extern void fn_80231A18(void);
extern u32 fn_80243DF8(void);
extern void fn_80243E30(u32 arg0);

void fn_8028541C(void *arg0) {
    u32 token;

    fn_8027CDF4(arg0, fn_80285490());
    token = lbl_80347D78;
    lbl_80347E00 = 0;
    fn_80231A18();
    fn_80243E30(lbl_80347D74 | 0xBABE0000);
    while (fn_80243DF8() != 0) {
    }
    fn_80243E30(token);
    while (fn_80243DF8() != 0) {
    }
}

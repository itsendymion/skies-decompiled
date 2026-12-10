typedef unsigned char u8;
typedef unsigned int u32;

extern void fn_8024FDD0(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7);

void fn_80250044(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8) {
    fn_8024FDD0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    *(u8 *)((u8 *)arg0 + 0x1F) = *(u8 *)((u8 *)arg0 + 0x1F) & 0xFFFFFFFD;
    *(u32 *)((u8 *)arg0 + 0x18) = arg8;
}

typedef unsigned int u32;

extern void fn_80257AF8(u32 addr, u32 size);

int fn_802581E4(void *unused, u32 start, u32 end) {
    (void)unused;

    if (start < end) {
        fn_80257AF8(start, end - start);
        return 0;
    }

    return 0x700;
}

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

void fn_8026A8BC(u8 *arg0) {
    u64 flags = *(u64 *)(arg0 + 0x114);

    if ((flags & 0x0000000000020000ULL) != 0) {
        return;
    }

    if (arg0[0x131] == 1) {
        u32 mask = 0x1000;

        if ((flags & mask) == 0) {
            *(u32 *)(arg0 + 0x13c) = 0;
        } else {
            *(u32 *)(arg0 + 0x13c) = *(u32 *)(arg0 + 0x134);
        }
    } else {
        *(u32 *)(arg0 + 0x13c) = *(u32 *)(arg0 + 0x134);
    }

    *(u32 *)(arg0 + 0x138) = arg0[0x130] << 16;
}

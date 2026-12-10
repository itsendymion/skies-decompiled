typedef unsigned int u32;

void fn_8024E228(u32 arg0, u32 arg1, u32 *out) {
    u32 addr = (((arg0 & 0xffffu) << 2) | 0xc8000000u) & ~0x003ff000u;
    u32 shifted = (arg1 & 0xffffu) << 12;
    u32 combined = addr | shifted;
    u32 masked = combined & ~0x00c00000u;

    *out = *(volatile u32 *)masked;
}

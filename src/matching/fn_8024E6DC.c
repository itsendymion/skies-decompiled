typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 *gx;

void fn_8024E6DC(s32 mode) {
    s32 hardware_mode;
    u8 *data;
    u32 gen_mode;
    u32 dirty_state;

    switch (mode) {
    case 1:
        hardware_mode = 2;
        break;
    case 2:
        hardware_mode = 1;
        break;
    default:
        hardware_mode = mode;
        break;
    }

    data = gx;
    gen_mode = *(u32 *)(data + 0x204);
    gen_mode = (gen_mode & ~0xC000U) | (hardware_mode << 14);
    *(u32 *)(data + 0x204) = gen_mode;

    dirty_state = *(u32 *)(data + 0x4F4);
    *(u32 *)(data + 0x4F4) = dirty_state | 4;
}

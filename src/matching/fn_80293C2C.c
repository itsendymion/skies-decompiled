typedef unsigned int u32;

extern u32 * motion_dispatch;

void motion_step_record(void) {
    u32 *base = motion_dispatch;
    u32 zero = 0;
    u32 value;

    value = base[0];
    value += base[2];
    base[0] = value;
    motion_dispatch[3] = value;

    base = motion_dispatch;
    base[4] = value + base[1];

    motion_dispatch[7] = zero;
}

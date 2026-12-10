typedef signed int s32;
typedef signed char s8;
typedef unsigned int u32;

extern u32 event_flag_bits[];
extern s32 lbl_80347144;
extern s8 lbl_80347148[4];

static inline s32 flag_get(u32 n)
{
    return (event_flag_bits[n >> 5] >> (n & 0x1F)) & 1;
}

static inline u32 flag_test(u32 n)
{
    return event_flag_bits[n >> 5] & (1U << (n & 0x1F));
}

void settings_refresh_option_bytes(void)
{
    s32 set;

    lbl_80347148[0] = lbl_80347144 != 0;
    set = flag_get(0x443);
    if (set) {
        lbl_80347148[1] = 1;
    } else {
        lbl_80347148[1] = 0;
    }
    if (flag_test(0x444)) {
        lbl_80347148[2] = 0;
    } else {
        lbl_80347148[2] = 1;
    }
    if (flag_test(0x445)) {
        lbl_80347148[3] = 1;
    } else {
        lbl_80347148[3] = 0;
    }
}

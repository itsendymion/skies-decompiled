typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80030AE8Arg {
    u8 index_0;
} Fn80030AE8Arg;

extern s32 battle_slot_status_bits(s32 index, u32 mask);

s8 battle_slot_status_code(u32 flags, const Fn80030AE8Arg *arg) {
    if (battle_slot_status_bits(arg->index_0, 0x200) != 0) {
        return 2;
    }

    return (flags >> 29) & 1;
}

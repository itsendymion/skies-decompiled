typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8002F598Masks {
    u32 masks[3][10];
} Fn8002F598Masks;

typedef struct Fn8002F598State {
    u8 pad_00[0x194];
    u32 flags_194[10];
} Fn8002F598State;

extern const Fn8002F598Masks lbl_802AD0F8;
extern Fn8002F598State battle_state;

static inline s32 fn_8002F598_scan(Fn8002F598Masks masks, s8 index) {
    u32 *mask = masks.masks[index];
    s8 count = 0;

    for (; count < 10; count++) {
        if ((battle_state.flags_194[count] & *mask) == 0) {
            break;
        }
        mask++;
    }
    return count >= 10;
}

s32 battle_state_flags_all_set_for_row(s8 index) {
    return fn_8002F598_scan(lbl_802AD0F8, index);
}

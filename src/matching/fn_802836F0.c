typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    char pad_00[0x1C];
    u32 value_1C;
    char pad_20[0xD4];
} Record802836F0;

extern Record802836F0 *lbl_80347D8C;

void fn_802836F0(s32 index, u32 value) {
    lbl_80347D8C[index].value_1C = value;
}

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8* ship_battle_table;
extern const double lbl_8034A698;

int ship_party_reached_threshold(void) {
    u8* ptr = *(u8**)(ship_battle_table + 0x20);
    s32 limit = *(s32*)(ptr + 0x14);
    s32 value = *(s32*)(ptr + 0x18);
    u32 result;

    result = (double)value >= lbl_8034A698 * (double)limit;
    return (u32)__cntlzw((u32)((u32)__cntlzw(result) >> 5)) >> 5;
}

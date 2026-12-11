typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotStatusCodeArg {
    u8 index_0;
} BattleSlotStatusCodeArg;

extern s32 battle_slot_status_bits(s32 index, u32 mask);

s8 battle_slot_status_code(u32 flags, const BattleSlotStatusCodeArg *arg) {
    if (battle_slot_status_bits(arg->index_0, 0x200) != 0) {
        return 2;
    }

    return (flags >> 29) & 1;
}

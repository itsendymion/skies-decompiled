typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

extern u8 *battle_piece_tasks[];
extern u8 *battle_members[];

extern void battle_action_status_roll_then_damage_61d0(s32 arg0, s16 index, s32 arg2, s32 value);

void battle_action_roll_then_source_all_hp(s32 index, s16 other_index, s32 arg2, s32 value) {
    battle_action_status_roll_then_damage_61d0(index, other_index, arg2, value);

    *(s16 *)(*(u8 **)(battle_piece_tasks[(s16)index] + 0x24) + 0x44) = 0;
    *(void **)(*(u8 **)(battle_piece_tasks[(s16)index] + 0x24) + 0x3C) =
        *(void **)(battle_members[(s16)index] + 0x14);
}

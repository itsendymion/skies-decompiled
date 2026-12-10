typedef signed short s16;
typedef unsigned char u8;

extern u8 *battle_piece_tasks[];
extern u8 *battle_members[];

extern void battle_action_damage(s16 index, void *arg1, void *arg2, int arg3);

void battle_action_damage_then_source_all_hp(s16 index, void *arg1, void *arg2) {
    battle_action_damage(index, arg1, arg2, 0);

    *(s16 *)(*(u8 **)(battle_piece_tasks[index] + 0x24) + 0x44) = 0;
    *(void **)(*(u8 **)(battle_piece_tasks[index] + 0x24) + 0x3C) =
        *(void **)(battle_members[index] + 0x14);
}

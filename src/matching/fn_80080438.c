typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern s32 current_battle_phase;
extern s32 lbl_80347348;
extern s16 battle_turn_wait_bits;
extern u8 *battle_piece_tasks[];

extern void battle_piece_task_start_command(void);

s32 battle_piece_task_interrupt(u8 *object) {
    u8 *state;
    s16 index;

    state = *(u8 **)(object + 0x24);
    index = *(s16 *)state;

    if ((u32)(current_battle_phase - 5) <= 1 ||
        current_battle_phase == 3 ||
        lbl_80347348 == 1) {
        battle_turn_wait_bits &= ~(1 << index);
        *(void (**)(void))battle_piece_tasks[index] = battle_piece_task_start_command;
        battle_piece_tasks[index][0x19] = 0;
        (*(u8 **)(object + 0x24))[0x50] = 0;
        return 1;
    }
    return 0;
}

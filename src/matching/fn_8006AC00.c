typedef signed short s16;
typedef unsigned char u8;

extern u8 *battle_piece_tasks[];
extern u8 battle_slots[];

extern void battle_action_status_roll(void *context, s16 index, void *arg2, void *arg3);

void battle_action_run_and_flag_hit(void *context, s16 index, void *arg2, void *arg3) {
    u8 *state;

    battle_action_status_roll(context, index, arg2, arg3);

    state = *(u8 **)(battle_piece_tasks[index] + 0x24);
    if (*(s16 *)(state + 0x44) != -1) {
        battle_slots[(index * 0x10) + 8] = 5;
    }
}

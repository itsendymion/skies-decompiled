typedef signed short s16;
typedef unsigned char u8;

extern u8 *battle_piece_tasks[];

extern void battle_slot_pick_idle_state(s16 index, int mode);
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_piece_task_reapply_then_release(void);

void battle_piece_task_reset_then_reapply(u8 *object)
{
    s16 index = *(s16 *)*(u8 **)(object + 0x24);

    switch (object[0x19]) {
    case 0:
        battle_slot_pick_idle_state(index, 0);
        object[0x19] = 1;
    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            *(void (**)(void))battle_piece_tasks[index] = battle_piece_task_reapply_then_release;
            battle_piece_tasks[index][0x19] = 0;
        }
        break;
    }
}

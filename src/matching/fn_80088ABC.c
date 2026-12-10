typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Work { s16 index_0; char pad_2[2]; u32 flags_4; } Work;
typedef struct Input { char pad_0[0x24]; Work *work_24; } Input;
typedef struct State { char pad_0[0x1C]; u32 flags_1C; } State;
typedef struct Callback { void (*callback_0)(void); char pad_4[0x15]; u8 state_19; } Callback;
extern State *battle_members[];
extern Callback *battle_piece_tasks[];
extern void battle_piece_task_idle_forward_twin(void);

void battle_command_guard_twin(Input *input)
{
    Work *work = input->work_24;
    s16 index = work->index_0;
    battle_members[index]->flags_1C |= 1;
    work->flags_4 |= 1;
    battle_piece_tasks[index]->callback_0 = battle_piece_task_idle_forward_twin;
    battle_piece_tasks[index]->state_19 = 0;
}

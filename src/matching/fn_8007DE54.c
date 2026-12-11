typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleHelperTaskSmallTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *handle_24;
} BattleHelperTaskSmallTask;

extern void *battle_helper_task;

extern void *arena_allocate_tracked(u32 size);
extern void sound_request_stop_by_id(u32 value);

void battle_helper_task_small(BattleHelperTaskSmallTask *task)
{
    switch (task->state_19) {
    case 0:
        task->handle_24 = arena_allocate_tracked(4);
        task->state_19 = 1;
    case 1:
        task->state_19 = 2;
        break;
    case 0xFF:
        sound_request_stop_by_id(1);
        task->flags_18 |= 0x40;
        battle_helper_task = 0;
        break;
    }
}

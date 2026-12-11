typedef struct BattlePortraitCreateTaskSlot {
    void* owner;
} BattlePortraitCreateTaskSlot;

typedef struct BattlePortraitCreateTaskState {
    unsigned char pad0[0x24];
    BattlePortraitCreateTaskSlot* slot;
} BattlePortraitCreateTaskState;

extern void* task_layer4;
extern BattlePortraitCreateTaskState* portrait_task;

BattlePortraitCreateTaskState* task_set_task(void* arg0, void (*arg1)(void*));
void* arena_allocate_tracked(unsigned int size);
void battle_portrait_task(void* arg0);

/* Creates the party portrait model task (callback battle_portrait_task) and its
   0xC-byte owner block, whose first word is `arg0`. */
void battle_portrait_create_task(void* arg0) {
    portrait_task = task_set_task(task_layer4, battle_portrait_task);
    portrait_task->slot = arena_allocate_tracked(0xC);
    portrait_task->slot->owner = arg0;
}

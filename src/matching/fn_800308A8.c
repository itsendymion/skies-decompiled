typedef struct BattleMainCreateTaskNode {
    char pad00[0x24];
    void *payload24;
} BattleMainCreateTaskNode;

typedef struct BattleMainCreateTaskGlobals {
    char pad00[0x68];
    BattleMainCreateTaskNode *node68;
} BattleMainCreateTaskGlobals;

extern void *task_layer4;
extern BattleMainCreateTaskGlobals battle_state;
extern void battle_intro_task(void);
extern BattleMainCreateTaskNode *task_set_task(void *pool, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_main_create_task(void) {
    BattleMainCreateTaskNode *node = task_set_task(task_layer4, battle_intro_task);
    arena_allocate_filled(&node->payload24, 0x204, 0);
    battle_state.node68 = node;
}

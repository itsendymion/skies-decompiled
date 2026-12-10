typedef struct Fn800308A8Node {
    char pad00[0x24];
    void *payload24;
} Fn800308A8Node;

typedef struct Fn800308A8Globals {
    char pad00[0x68];
    Fn800308A8Node *node68;
} Fn800308A8Globals;

extern void *task_layer4;
extern Fn800308A8Globals battle_state;
extern void battle_intro_task(void);
extern Fn800308A8Node *task_set_task(void *pool, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_main_create_task(void) {
    Fn800308A8Node *node = task_set_task(task_layer4, battle_intro_task);
    arena_allocate_filled(&node->payload24, 0x204, 0);
    battle_state.node68 = node;
}

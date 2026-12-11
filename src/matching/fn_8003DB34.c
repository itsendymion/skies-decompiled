typedef unsigned int u32;
typedef struct Fn8003DB34Node Fn8003DB34Node;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleTaskNodeCreateCountedGlobals;

extern void *task_layer4;
extern BattleTaskNodeCreateCountedGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern Fn8003DB34Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);

Fn8003DB34Node *battle_task_node_create_counted(void (*callback)(void)) {
    Fn8003DB34Node *node = task_set_task(task_layer4, callback);
    if (node == 0) {
        debug_print_compiled_out(battle_task_null_message);
    }
    if (((u32)node & 0x1F) != 0) {
        debug_print_compiled_out(battle_task_misaligned_message);
    }
    battle_state.count1C4++;
    return node;
}

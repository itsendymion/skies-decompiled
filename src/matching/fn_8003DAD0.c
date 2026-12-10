typedef unsigned int u32;
typedef struct Fn8003DAD0Node Fn8003DAD0Node;

extern void *task_layer4;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern Fn8003DAD0Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);

Fn8003DAD0Node *battle_task_node_create(void (*callback)(void)) {
    Fn8003DAD0Node *node = task_set_task(task_layer4, callback);
    if (node == 0) {
        debug_print_compiled_out(battle_task_null_message);
    }
    if (((u32)node & 0x1F) != 0) {
        debug_print_compiled_out(battle_task_misaligned_message);
    }
    return node;
}

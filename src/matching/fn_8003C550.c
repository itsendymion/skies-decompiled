typedef unsigned int u32;

typedef struct {
    char bytes[0x1A0];
} fn_8003C550_inner_copy;

typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x194];
} fn_8003C550_arg0_inner;

typedef struct {
    char pad0[0xC];
    fn_8003C550_arg0_inner *unkC;
} fn_8003C550_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C550_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C550_inner *unk24;
} fn_8003C550_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C550_globals;

typedef struct {
    char bytes[0x4C];
} fn_8003C550_snapshot;

typedef struct {
    char pad0[0x4];
    fn_8003C550_arg1 *unk4;
    char pad8[0x14];
    fn_8003C550_inner_copy copy;
} fn_8003C550_child_payload;

typedef struct {
    fn_8003C550_snapshot snapshot;
    fn_8003C550_child_payload *unk4C;
} fn_8003C550_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C550_payload *unk24;
} fn_8003C550_node;

extern void *task_layer4;
extern fn_8003C550_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(fn_8003C550_arg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, fn_8003C550_snapshot *arg1);
extern void battle_attached_effect_model_task(void);
extern fn_8003C550_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "MOVE MODEL" (effect_commands_group3 entry 13, id 0x0C, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_attached_effect_model_task task (renderable effect) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_move_model_start(fn_8003C550_arg0 *arg0, fn_8003C550_arg1 *arg1) {
    fn_8003C550_arg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C550_snapshot snapshot;
        fn_8003C550_node *node;
        fn_8003C550_payload *payload;
        fn_8003C550_child_payload *child;

        /* Load the 0x4C-byte snapshot for the resource id at +0x08. */
        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_attached_effect_model_task);
        if (node == 0) {
            /* "Error: tasSetTask" -- logged only; execution continues. */
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            /* "Error: tasSetTask align" (task not 32-byte aligned). */
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Pending-task count; the task decrements it when it finishes. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;
        payload->snapshot = snapshot;
        arena_allocate_filled(&payload->unk4C, 0x1C0, 0);
        child = payload->unk4C;
        child->copy = *(fn_8003C550_inner_copy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

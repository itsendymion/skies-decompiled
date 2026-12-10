typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} fn_8003C838_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C838_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C838_inner *unk24;
} fn_8003C838_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C838_globals;

typedef struct {
    char pad0[0x4];
    fn_8003C838_arg1 *unk4;
    void *unk8;
} fn_8003C838_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C838_payload *unk24;
} fn_8003C838_node;

extern void *task_layer4;
extern fn_8003C838_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_timed_actor_selection_task(void);
extern fn_8003C838_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "CALL EFFECT" (effect_commands_group3 entry 36, id 0x24, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_command_timed_actor_selection_task task (actor selection) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_call_effect_start(fn_8003C838_arg0 *arg0, fn_8003C838_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C838_node *node = task_set_task(task_layer4, battle_command_timed_actor_selection_task);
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
        arena_allocate_filled(&node->unk24, 0xC, 0);
        {
            fn_8003C838_payload *payload = node->unk24;
            payload->unk8 = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

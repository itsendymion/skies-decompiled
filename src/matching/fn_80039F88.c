typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} fn_80039F88_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_80039F88_inner;

typedef struct {
    char pad0[0x24];
    fn_80039F88_inner *unk24;
} fn_80039F88_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_80039F88_globals;

typedef struct {
    char pad0[0x8];
    fn_80039F88_arg1 *unk8;
    void *unkC;
} fn_80039F88_child_payload;

typedef struct {
    char pad0[0x4C];
    fn_80039F88_child_payload *unk4C;
} fn_80039F88_payload;

typedef struct {
    char pad0[0x24];
    fn_80039F88_payload *unk24;
} fn_80039F88_node;

extern void *task_layer4;
extern fn_80039F88_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_zoom_screen_task(void);
extern fn_80039F88_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x34 "ZOOM SCREEN" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_zoom_screen_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_zoom_screen_start(fn_80039F88_arg0 *arg0, fn_80039F88_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_80039F88_node *node = task_set_task(task_layer4, battle_command_zoom_screen_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            fn_80039F88_payload *payload = node->unk24;
            arena_allocate_filled(&payload->unk4C, 0x10, 0);
            {
                fn_80039F88_child_payload *child = payload->unk4C;
                child->unkC = unkC;
                child->unk8 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

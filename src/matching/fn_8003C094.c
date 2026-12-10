typedef unsigned int u32;

typedef struct {
    char bytes[0x11C];
} fn_8003C094_inner_copy;

typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x110];
} fn_8003C094_arg0_inner;

typedef struct {
    char pad0[0xC];
    fn_8003C094_arg0_inner *unkC;
} fn_8003C094_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C094_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C094_inner *unk24;
} fn_8003C094_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C094_globals;

typedef struct {
    char bytes[0x4C];
} fn_8003C094_snapshot;

typedef struct {
    char pad0[0x4];
    fn_8003C094_arg1 *unk4;
    fn_8003C094_inner_copy copy;
} fn_8003C094_child_payload;

typedef struct {
    fn_8003C094_snapshot snapshot;
    fn_8003C094_child_payload *unk4C;
} fn_8003C094_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C094_payload *unk24;
} fn_8003C094_node;

extern void *task_layer4;
extern fn_8003C094_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(fn_8003C094_arg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, fn_8003C094_snapshot *arg1);
extern void battle_texture_animation_effect_task(void);
extern fn_8003C094_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x0E "FACECHANGE" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_texture_animation_effect_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_facechange_start(fn_8003C094_arg0 *arg0, fn_8003C094_arg1 *arg1) {
    fn_8003C094_arg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C094_snapshot snapshot;
        fn_8003C094_node *node;
        fn_8003C094_payload *payload;
        fn_8003C094_child_payload *child;

        if (unkC->unk8 != 0) {
            /* 0x4C-byte record for the id at params +0x8. */
            battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        }

        node = task_set_task(task_layer4, battle_texture_animation_effect_task);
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
        payload = node->unk24;

        if (unkC->unk8 != 0) {
            payload->snapshot = snapshot;
        }

        arena_allocate_filled(&payload->unk4C, 0x124, 0);
        child = payload->unk4C;
        child->copy = *(fn_8003C094_inner_copy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

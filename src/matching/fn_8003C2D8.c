typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} fn_8003C2D8_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C2D8_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C2D8_inner *unk24;
} fn_8003C2D8_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C2D8_globals;

typedef struct {
    char bytes[0x4C];
} fn_8003C2D8_snapshot;

typedef struct {
    char pad0[0x4];
    fn_8003C2D8_arg1 *unk4;
    char pad8[0x14];
    void *unk1C;
} fn_8003C2D8_child_payload;

typedef struct {
    fn_8003C2D8_snapshot snapshot;
    fn_8003C2D8_child_payload *unk4C;
} fn_8003C2D8_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C2D8_payload *unk24;
} fn_8003C2D8_node;

extern void *task_layer4;
extern fn_8003C2D8_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_character_attachment_object(fn_8003C2D8_arg1 *arg0, int arg1, fn_8003C2D8_snapshot **arg2);
extern void battle_command_draqma_hand_task(void);
extern fn_8003C2D8_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x25 "DRAQMA HAND" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_draqma_hand_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_draqma_hand_start(fn_8003C2D8_arg0 *arg0, fn_8003C2D8_arg1 *arg1) {
    void *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C2D8_snapshot *snapshot;
        fn_8003C2D8_node *node;
        fn_8003C2D8_payload *payload;
        fn_8003C2D8_child_payload *child;

        /* Selector 1 record pointer; left unset when the entry is absent. */
        battle_character_attachment_object(arg1, 1, &snapshot);
        node = task_set_task(task_layer4, battle_command_draqma_hand_task);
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
        payload->snapshot = *snapshot;
        arena_allocate_filled(&payload->unk4C, 0x20, 0);
        child = payload->unk4C;
        child->unk1C = unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

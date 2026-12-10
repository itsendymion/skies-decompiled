typedef unsigned int u32;

typedef struct {
    char pad0[0x18];
} fn_800393AC_owner;

typedef struct {
    char pad0[0xC];
    fn_800393AC_owner *unkC;
} fn_800393AC_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_800393AC_inner;

typedef struct {
    char pad0[0x24];
    fn_800393AC_inner *unk24;
} fn_800393AC_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_800393AC_globals;

typedef struct {
    char pad0[0x4C];
} fn_800393AC_copy;

typedef struct {
    char pad0[0x4];
    fn_800393AC_arg1 *unk4;
    char pad8[0x4C];
    fn_800393AC_owner owner;
} fn_800393AC_payload;

typedef struct {
    char pad0[0x24];
    fn_800393AC_payload *unk24;
} fn_800393AC_node;

extern void *task_layer4;
extern fn_800393AC_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, fn_800393AC_copy *arg1);
extern void battle_command_motion_pause2_task(void);
extern fn_800393AC_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x40 "MOTION PAUSE2" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_motion_pause2_task task with a 0x6C-byte payload and returns 1; else 0.
 */
int battle_command_motion_pause2_start(fn_800393AC_arg0 *arg0, fn_800393AC_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    fn_800393AC_owner *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_800393AC_copy copy;
        fn_800393AC_node *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(((void **)unkC)[2], &copy);
        node = task_set_task(task_layer4, battle_command_motion_pause2_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x6C, 0);
        {
            fn_800393AC_payload *payload = node->unk24;
            *(fn_800393AC_copy *)&payload->pad8[0] = copy;
            payload->owner = *unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

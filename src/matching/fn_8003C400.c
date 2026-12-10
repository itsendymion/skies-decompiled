typedef unsigned int u32;

typedef struct {
    char bytes[0x174];
} fn_8003C400_inner_copy;

typedef struct {
    fn_8003C400_inner_copy copy;
} fn_8003C400_arg0_inner;

typedef struct {
    char pad0[0xC];
    fn_8003C400_arg0_inner *unkC;
} fn_8003C400_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C400_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C400_inner *unk24;
} fn_8003C400_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C400_globals;

typedef struct {
    char bytes[0x4C];
} fn_8003C400_snapshot;

typedef struct {
    char pad0[0x8];
    fn_8003C400_arg1 *unk8;
    char padC[0x20];
    fn_8003C400_inner_copy copy;
} fn_8003C400_child_payload;

typedef struct {
    fn_8003C400_snapshot snapshot;
    fn_8003C400_child_payload *unk4C;
} fn_8003C400_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C400_payload *unk24;
} fn_8003C400_node;

extern void *task_layer4;
extern fn_8003C400_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(fn_8003C400_arg0_inner *arg0, void *arg1);
extern void battle_character_attachment_object(fn_8003C400_arg1 *arg0, int arg1, fn_8003C400_snapshot **arg2);
extern void battle_orbiting_effect_task(void);
extern fn_8003C400_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "HIT WEAPON" (effect_commands_group3 entry 14, id 0x0D, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_orbiting_effect_task task (attached effect) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_hit_weapon_start(fn_8003C400_arg0 *arg0, fn_8003C400_arg1 *arg1) {
    fn_8003C400_arg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C400_snapshot *snapshot;
        fn_8003C400_node *node;
        fn_8003C400_payload *payload;
        fn_8003C400_child_payload *child;

        /* Return value ignored: snapshot stays uninitialised if entry 1 is missing. */
        battle_character_attachment_object(arg1, 1, &snapshot);
        node = task_set_task(task_layer4, battle_orbiting_effect_task);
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
        payload->snapshot = *snapshot;
        arena_allocate_filled(&payload->unk4C, 0x1A0, 0);
        child = payload->unk4C;
        /* First 0x174 bytes of the resource. */
        child->copy = unkC->copy;
        child->unk8 = arg1;
    } else {
        return 0;
    }

    return 1;
}

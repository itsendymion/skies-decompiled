typedef unsigned int u32;

typedef struct {
    char bytes[0x38];
} fn_8003C9E0_copy;

typedef struct {
    char pad0[0xC];
    fn_8003C9E0_copy *unkC;
} fn_8003C9E0_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003C9E0_inner;

typedef struct {
    char pad0[0x24];
    fn_8003C9E0_inner *unk24;
} fn_8003C9E0_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003C9E0_globals;

typedef struct {
    char pad0[0x4];
    fn_8003C9E0_arg1 *unk4;
    char pad8[0x1C];
    fn_8003C9E0_copy copy;
} fn_8003C9E0_payload;

typedef struct {
    char pad0[0x24];
    fn_8003C9E0_payload *unk24;
} fn_8003C9E0_node;

extern void *task_layer4;
extern fn_8003C9E0_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_target_sweep_task(void);
extern fn_8003C9E0_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_colision_box_start(fn_8003C9E0_arg0 *arg0, fn_8003C9E0_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    fn_8003C9E0_copy *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003C9E0_node *node = task_set_task(task_layer4, battle_target_sweep_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x5C, 0);
        {
            fn_8003C9E0_payload *payload = node->unk24;
            payload->copy = *unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

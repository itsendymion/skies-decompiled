typedef unsigned int u32;

typedef struct {
    char bytes[0x28];
} fn_8003CB20_copy;

typedef struct {
    char pad0[0xC];
    fn_8003CB20_copy *unkC;
} fn_8003CB20_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003CB20_inner;

typedef struct {
    char pad0[0x24];
    fn_8003CB20_inner *unk24;
} fn_8003CB20_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003CB20_globals;

typedef struct {
    char pad0[0x4];
    fn_8003CB20_copy copy;
} fn_8003CB20_payload;

typedef struct {
    char pad0[0x24];
    fn_8003CB20_payload *unk24;
} fn_8003CB20_node;

extern void *task_layer4;
extern fn_8003CB20_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_task_four_timed_actions(void);
extern fn_8003CB20_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_stage_fade_start(fn_8003CB20_arg0 *arg0, fn_8003CB20_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    fn_8003CB20_copy *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003CB20_node *node = task_set_task(task_layer4, battle_command_task_four_timed_actions);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x2C, 0);
        {
            fn_8003CB20_payload *payload = node->unk24;
            payload->copy = *unkC;
        }
    } else {
        return 0;
    }

    return 1;
}

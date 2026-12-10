typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} fn_80038534_owner;

typedef struct {
    char pad0[0xC];
    fn_80038534_owner *unkC;
} fn_80038534_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_80038534_inner;

typedef struct {
    char pad0[0x24];
    fn_80038534_inner *unk24;
} fn_80038534_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_80038534_globals;

typedef struct {
    char pad0[0x4C];
} fn_80038534_copy;

typedef struct {
    char pad0[0x4];
    fn_80038534_arg1 *unk4;
    char pad8[0x60];
    fn_80038534_owner *unk68;
} fn_80038534_child;

typedef struct {
    fn_80038534_copy copy;
    fn_80038534_child *unk4C;
} fn_80038534_payload;

typedef struct {
    char pad0[0x24];
    fn_80038534_payload *unk24;
} fn_80038534_node;

extern void *task_layer4;
extern fn_80038534_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, fn_80038534_copy *arg1);
extern void battle_attached_effect_tweaked_task(void);
extern fn_80038534_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_putmodel_minus_start(fn_80038534_arg0 *arg0, fn_80038534_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    fn_80038534_owner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_80038534_copy copy;
        fn_80038534_node *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_attached_effect_tweaked_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            fn_80038534_payload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x70, 0);
            {
                fn_80038534_child *child = payload->unk4C;
                child->unk68 = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

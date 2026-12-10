typedef unsigned int u32;
typedef short s16;

typedef struct {
    u32 words[6];
} fn_8003D040_copy;

typedef struct {
    char pad0[0xC];
    fn_8003D040_copy *unkC;
} fn_8003D040_arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} fn_8003D040_inner;

typedef struct {
    char pad0[0x24];
    fn_8003D040_inner *unk24;
} fn_8003D040_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003D040_globals;

typedef struct {
    char pad0[0x4];
    fn_8003D040_arg1 *unk4;
    char pad8[0x4C];
    fn_8003D040_copy copy;
} fn_8003D040_payload;

typedef struct {
    char pad0[0x24];
    fn_8003D040_payload *unk24;
} fn_8003D040_node;

extern void *task_layer4;
extern fn_8003D040_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_motion_pause_task(void);
extern fn_8003D040_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_motion_pause_start(fn_8003D040_arg0 *arg0, fn_8003D040_arg1 *arg1) {
    fn_8003D040_copy *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        fn_8003D040_node *node = task_set_task(task_layer4, battle_command_motion_pause_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x6C, 0);
        {
            fn_8003D040_payload *payload = node->unk24;
            payload->copy = *unkC;
            payload->unk4 = arg1;
            ((s16 *)&payload->copy)[3] |= 0x2000;
        }
    } else {
        return 0;
    }

    return 1;
}

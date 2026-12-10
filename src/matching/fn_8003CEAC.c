typedef unsigned int u32;

typedef struct {
    char bytes[0x28];
} fn_8003CEAC_copy;

typedef struct {
    char pad0[0xC];
    fn_8003CEAC_copy *unkC;
} fn_8003CEAC_arg0;

typedef struct {
    char pad0[0x10];
    char *unk10;
    char pad14[0x38];
    void *unk4C;
} fn_8003CEAC_inner;

typedef struct {
    char pad0[0x24];
    fn_8003CEAC_inner *unk24;
} fn_8003CEAC_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003CEAC_globals;

typedef struct {
    char pad0[0x4];
    fn_8003CEAC_arg1 *unk4;
    char pad8[0xC];
    fn_8003CEAC_copy copy;
} fn_8003CEAC_payload;

typedef struct {
    char pad0[0x24];
    fn_8003CEAC_payload *unk24;
} fn_8003CEAC_node;

extern void *task_layer4;
extern fn_8003CEAC_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_name_classify_six_pairs(void *arg0);
extern void battle_command_weapon_cont_task(void);
extern void battle_weapon_effect_controller_task(void);
extern fn_8003CEAC_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_weapon_cont_start(fn_8003CEAC_arg0 *arg0, fn_8003CEAC_arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    fn_8003CEAC_copy *unkC = arg0->unkC;
    fn_8003CEAC_node *payload_node;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        if ((signed char)battle_name_classify_six_pairs(arg1->unk24->unk10 + 0xC) == 2) {
            fn_8003CEAC_node *node = task_set_task(task_layer4, battle_command_weapon_cont_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            payload_node = node;
        } else {
            fn_8003CEAC_node *node = task_set_task(task_layer4, battle_weapon_effect_controller_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            payload_node = node;
        }

        arena_allocate_filled(&payload_node->unk24, 0x3C, 0);
        {
            fn_8003CEAC_payload *payload = payload_node->unk24;
            payload->copy = *unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

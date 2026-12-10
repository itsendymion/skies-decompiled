typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *unkC; } Fn8003D780Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003D780Inner;
typedef struct { char pad0[0x24]; Fn8003D780Inner *unk24; } Fn8003D780Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003D780Globals;
typedef struct {
    char pad0[0x4];
    Fn8003D780Arg1 *unk4;
    char pad8[0xE4];
    void *unkEC;
} Fn8003D780Payload;
typedef struct { char pad0[0x24]; Fn8003D780Payload *unk24; } Fn8003D780Node;

extern void *task_layer4;
extern Fn8003D780Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_stage_light_task(void);
extern Fn8003D780Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_stage_light_start(Fn8003D780Arg0 *arg0, Fn8003D780Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003D780Node *node = task_set_task(task_layer4, battle_command_stage_light_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0xF0, 0);
        {
            Fn8003D780Payload *payload = node->unk24;
            payload->unkEC = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }
    return 1;
}

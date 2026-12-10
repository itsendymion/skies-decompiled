typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *unkC; } Fn8003D854Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003D854Inner;
typedef struct { char pad0[0x24]; Fn8003D854Inner *unk24; } Fn8003D854Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003D854Globals;
typedef struct {
    char pad0[0x4];
    Fn8003D854Arg1 *unk4;
    char pad8[0x8];
    void *unk10;
} Fn8003D854Payload;
typedef struct { char pad0[0x24]; Fn8003D854Payload *unk24; } Fn8003D854Node;

extern void *task_layer4;
extern Fn8003D854Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_set_pause_ex_task(void);
extern Fn8003D854Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "SET PAUSE EX" (effect_commands_group3 entry 80, id 0x50, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_command_set_pause_ex_task task (scheduled actions) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_set_pause_ex_start(Fn8003D854Arg0 *arg0, Fn8003D854Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003D854Node *node = task_set_task(task_layer4, battle_command_set_pause_ex_task);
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
        arena_allocate_filled(&node->unk24, 0x14, 0);
        {
            Fn8003D854Payload *payload = node->unk24;
            payload->unk10 = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }
    return 1;
}

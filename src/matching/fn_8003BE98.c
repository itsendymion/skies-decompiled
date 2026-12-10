typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *unkC; } Fn8003BE98Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003BE98Inner;
typedef struct { char pad0[0x24]; Fn8003BE98Inner *unk24; } Fn8003BE98Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003BE98Globals;
typedef struct { char pad0[8]; Fn8003BE98Arg1 *unk8; void *unkC; } Fn8003BE98Payload;
typedef struct { char pad0[0x24]; Fn8003BE98Payload *unk24; } Fn8003BE98Node;

extern void *task_layer4;
extern Fn8003BE98Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_chara_color_task(void);
extern Fn8003BE98Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x16 "CHARA COLOR" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_chara_color_task task with a 0x10-byte payload and returns 1; else 0.
 */
int battle_command_chara_color_start(Fn8003BE98Arg0 *arg0, Fn8003BE98Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003BE98Node *node = task_set_task(task_layer4, battle_command_chara_color_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x10, 0);
        {
            Fn8003BE98Payload *payload = node->unk24;
            payload->unkC = unkC;
            payload->unk8 = arg1;
        }
    } else {
        return 0;
    }
    return 1;
}

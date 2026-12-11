typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandRangehitStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandRangehitStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandRangehitStartInner *unk24;
} BattleCommandRangehitStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandRangehitStartGlobals;

typedef struct {
    char pad0[0x18];
    BattleCommandRangehitStartArg1 *unk18;
    char pad1C[0x4];
    void *unk20;
} BattleCommandRangehitStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandRangehitStartPayload *unk24;
} BattleCommandRangehitStartNode;

extern void *task_layer4;
extern BattleCommandRangehitStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_area_effect_task(void);
extern BattleCommandRangehitStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "RANGEHIT" (effect_commands_group3 entry 41, id 0x29, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_command_area_effect_task task (registry gather) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_rangehit_start(BattleCommandRangehitStartArg0 *arg0, BattleCommandRangehitStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandRangehitStartNode *node = task_set_task(task_layer4, battle_command_area_effect_task);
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
        arena_allocate_filled(&node->unk24, 0x24, 0);
        {
            BattleCommandRangehitStartPayload *payload = node->unk24;
            payload->unk20 = unkC;
            payload->unk18 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

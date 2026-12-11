typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandCallEffectStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandCallEffectStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandCallEffectStartInner *unk24;
} BattleCommandCallEffectStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandCallEffectStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandCallEffectStartArg1 *unk4;
    void *unk8;
} BattleCommandCallEffectStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandCallEffectStartPayload *unk24;
} BattleCommandCallEffectStartNode;

extern void *task_layer4;
extern BattleCommandCallEffectStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_timed_actor_selection_task(void);
extern BattleCommandCallEffectStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "CALL EFFECT" (effect_commands_group3 entry 36, id 0x24, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_command_timed_actor_selection_task task (actor selection) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_call_effect_start(BattleCommandCallEffectStartArg0 *arg0, BattleCommandCallEffectStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandCallEffectStartNode *node = task_set_task(task_layer4, battle_command_timed_actor_selection_task);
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
        arena_allocate_filled(&node->unk24, 0xC, 0);
        {
            BattleCommandCallEffectStartPayload *payload = node->unk24;
            payload->unk8 = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

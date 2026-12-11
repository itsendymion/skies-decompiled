typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandAllhitStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandAllhitStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandAllhitStartInner *unk24;
} BattleCommandAllhitStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandAllhitStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandAllhitStartArg1 *unk4;
    char pad8[0x24];
    void *unk2C;
} BattleCommandAllhitStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandAllhitStartPayload *unk24;
} BattleCommandAllhitStartNode;

extern void *task_layer4;
extern BattleCommandAllhitStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_expanding_ring_task(void);
extern BattleCommandAllhitStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "ALLHIT" (effect_commands_group3 entry 35, id 0x23, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_expanding_ring_task task (expanding-ring contact) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_allhit_start(BattleCommandAllhitStartArg0 *arg0, BattleCommandAllhitStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandAllhitStartNode *node = task_set_task(task_layer4, battle_expanding_ring_task);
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
        arena_allocate_filled(&node->unk24, 0x30, 0);
        {
            BattleCommandAllhitStartPayload *payload = node->unk24;
            payload->unk2C = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

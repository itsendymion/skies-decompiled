typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandCrewWazaStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandCrewWazaStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandCrewWazaStartInner *unk24;
} BattleCommandCrewWazaStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandCrewWazaStartGlobals;

typedef struct {
    char pad0[0x30];
    BattleCommandCrewWazaStartArg1 *unk30;
    void *unk34;
} BattleCommandCrewWazaStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandCrewWazaStartPayload *unk24;
} BattleCommandCrewWazaStartNode;

extern void *task_layer4;
extern BattleCommandCrewWazaStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_crew_waza_task(void);
extern BattleCommandCrewWazaStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x4D "CREW WAZA" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_crew_waza_task task with a 0x38-byte payload and returns 1; else 0.
 */
int battle_command_crew_waza_start(BattleCommandCrewWazaStartArg0 *arg0, BattleCommandCrewWazaStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandCrewWazaStartNode *node = task_set_task(task_layer4, battle_command_crew_waza_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x38, 0);
        {
            BattleCommandCrewWazaStartPayload *payload = node->unk24;
            payload->unk34 = unkC;
            payload->unk30 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

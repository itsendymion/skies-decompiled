typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
    void *unkC;
} BattleCommandParticleSprStartArg0_inner;

typedef struct {
    char pad0[0xC];
    BattleCommandParticleSprStartArg0_inner *unkC;
} BattleCommandParticleSprStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandParticleSprStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandParticleSprStartInner *unk24;
} BattleCommandParticleSprStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandParticleSprStartGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandParticleSprStartSnapshot;

typedef struct {
    char pad0[0x4];
    BattleCommandParticleSprStartArg1 *unk4;
    char pad8[0x24];
    BattleCommandParticleSprStartArg0_inner *unk2C;
} BattleCommandParticleSprStartChild_payload;

typedef struct {
    BattleCommandParticleSprStartSnapshot snapshot;
    BattleCommandParticleSprStartChild_payload *unk4C;
} BattleCommandParticleSprStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandParticleSprStartPayload *unk24;
} BattleCommandParticleSprStartNode;

extern void *task_layer4;
extern BattleCommandParticleSprStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandParticleSprStartArg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandParticleSprStartSnapshot *arg1);
extern void battle_command_particle_spr_task(void);
extern BattleCommandParticleSprStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x33 "PARTICLE SPR" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_particle_spr_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_particle_spr_start(BattleCommandParticleSprStartArg0 *arg0, BattleCommandParticleSprStartArg1 *arg1) {
    BattleCommandParticleSprStartArg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandParticleSprStartSnapshot snapshot;
        BattleCommandParticleSprStartNode *node;
        BattleCommandParticleSprStartPayload *payload;
        BattleCommandParticleSprStartChild_payload *child;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(unkC->unk8, &snapshot);

        node = task_set_task(task_layer4, battle_command_particle_spr_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;
        payload->snapshot = snapshot;
        arena_allocate_filled(&payload->unk4C, 0x30, 0);
        child = payload->unk4C;
        child->unk2C = unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

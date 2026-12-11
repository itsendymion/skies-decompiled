typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
    void *unkC;
} BattleCommandTargetSprStartArg0_inner;

typedef struct {
    char pad0[0xC];
    BattleCommandTargetSprStartArg0_inner *unkC;
} BattleCommandTargetSprStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandTargetSprStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandTargetSprStartInner *unk24;
} BattleCommandTargetSprStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandTargetSprStartGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandTargetSprStartSnapshot;

typedef struct {
    char pad0[0x8];
    BattleCommandTargetSprStartArg1 *unk8;
    char padC[0x28];
    BattleCommandTargetSprStartArg0_inner *unk34;
} BattleCommandTargetSprStartChild_payload;

typedef struct {
    BattleCommandTargetSprStartSnapshot snapshot;
    BattleCommandTargetSprStartChild_payload *unk4C;
} BattleCommandTargetSprStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandTargetSprStartPayload *unk24;
} BattleCommandTargetSprStartNode;

extern void *task_layer4;
extern BattleCommandTargetSprStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandTargetSprStartArg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandTargetSprStartSnapshot *arg1);
extern void battle_homing_projectile_emitter_task(void);
extern BattleCommandTargetSprStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x14 "TARGET SPR" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_homing_projectile_emitter_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_target_spr_start(BattleCommandTargetSprStartArg0 *arg0, BattleCommandTargetSprStartArg1 *arg1) {
    BattleCommandTargetSprStartArg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandTargetSprStartSnapshot snapshot;
        BattleCommandTargetSprStartNode *node;
        BattleCommandTargetSprStartPayload *payload;
        BattleCommandTargetSprStartChild_payload *child;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(unkC->unk8, &snapshot);

        node = task_set_task(task_layer4, battle_homing_projectile_emitter_task);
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
        arena_allocate_filled(&payload->unk4C, 0x38, 0);
        child = payload->unk4C;
        child->unk34 = unkC;
        child->unk8 = arg1;
    } else {
        return 0;
    }

    return 1;
}

typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
    void *unkC;
} BattleCommandScreenshotStartArg0_inner;

typedef struct {
    char pad0[0xC];
    BattleCommandScreenshotStartArg0_inner *unkC;
} BattleCommandScreenshotStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandScreenshotStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandScreenshotStartInner *unk24;
} BattleCommandScreenshotStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandScreenshotStartGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandScreenshotStartSnapshot;

typedef struct {
    BattleCommandScreenshotStartSnapshot snapshot;
    char pad4C[0x8];
    BattleCommandScreenshotStartArg1 *unk54;
    char pad58[0x34];
    BattleCommandScreenshotStartArg0_inner *unk8C;
} BattleCommandScreenshotStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandScreenshotStartPayload *unk24;
} BattleCommandScreenshotStartNode;

extern void *task_layer4;
extern BattleCommandScreenshotStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandScreenshotStartArg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandScreenshotStartSnapshot *arg1);
extern void battle_command_screenshot_task(void);
extern BattleCommandScreenshotStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x30 "SCREENSHOT" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_screenshot_task task with a 0x90-byte payload and returns 1; else 0.
 */
int battle_command_screenshot_start(BattleCommandScreenshotStartArg0 *arg0, BattleCommandScreenshotStartArg1 *arg1) {
    BattleCommandScreenshotStartArg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandScreenshotStartSnapshot snapshot;
        BattleCommandScreenshotStartNode *node;
        BattleCommandScreenshotStartPayload *payload;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(unkC->unk8, &snapshot);

        node = task_set_task(task_layer4, battle_command_screenshot_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x90, 0);
        payload = node->unk24;
        payload->snapshot = snapshot;
        payload->unk8C = unkC;
        payload->unk54 = arg1;
    } else {
        return 0;
    }

    return 1;
}

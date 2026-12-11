typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandCameraEffectStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandCameraEffectStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandCameraEffectStartInner *unk24;
} BattleCommandCameraEffectStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandCameraEffectStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandCameraEffectStartArg1 *unk4;
    char pad8[0x1C];
    void *unk24;
} BattleCommandCameraEffectStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandCameraEffectStartPayload *unk24;
} BattleCommandCameraEffectStartNode;

extern void *task_layer4;
extern BattleCommandCameraEffectStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_camera_effect_task(void);
extern BattleCommandCameraEffectStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x3E "CAMERA EFFECT" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_camera_effect_task task with a 0x28-byte payload and returns 1; else 0.
 */
int battle_command_camera_effect_start(BattleCommandCameraEffectStartArg0 *arg0, BattleCommandCameraEffectStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandCameraEffectStartNode *node = task_set_task(task_layer4, battle_command_camera_effect_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x28, 0);
        {
            BattleCommandCameraEffectStartPayload *payload = node->unk24;
            payload->unk24 = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

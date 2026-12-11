typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandCharaBreakStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandCharaBreakStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandCharaBreakStartInner *unk24;
} BattleCommandCharaBreakStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandCharaBreakStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandCharaBreakStartArg1 *unk4;
    char pad8[0xC];
    void *unk14;
} BattleCommandCharaBreakStartChild_payload;

typedef struct {
    char pad0[0x4C];
    BattleCommandCharaBreakStartChild_payload *unk4C;
} BattleCommandCharaBreakStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandCharaBreakStartPayload *unk24;
} BattleCommandCharaBreakStartNode;

extern void *task_layer4;
extern BattleCommandCharaBreakStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_chara_break_task(void);
extern BattleCommandCharaBreakStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x26 "CHARA BREAK" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_chara_break_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_chara_break_start(BattleCommandCharaBreakStartArg0 *arg0, BattleCommandCharaBreakStartArg1 *arg1) {
    void *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandCharaBreakStartNode *node = task_set_task(task_layer4, battle_command_chara_break_task);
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
        {
            BattleCommandCharaBreakStartPayload *payload = node->unk24;
            arena_allocate_filled(&payload->unk4C, 0x18, 0);
            {
                BattleCommandCharaBreakStartChild_payload *child = payload->unk4C;
                child->unk14 = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

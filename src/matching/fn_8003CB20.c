typedef unsigned int u32;

typedef struct {
    char bytes[0x28];
} BattleCommandStageFadeStartCopy;

typedef struct {
    char pad0[0xC];
    BattleCommandStageFadeStartCopy *unkC;
} BattleCommandStageFadeStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandStageFadeStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandStageFadeStartInner *unk24;
} BattleCommandStageFadeStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandStageFadeStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandStageFadeStartCopy copy;
} BattleCommandStageFadeStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandStageFadeStartPayload *unk24;
} BattleCommandStageFadeStartNode;

extern void *task_layer4;
extern BattleCommandStageFadeStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_task_four_timed_actions(void);
extern BattleCommandStageFadeStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_stage_fade_start(BattleCommandStageFadeStartArg0 *arg0, BattleCommandStageFadeStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandStageFadeStartCopy *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandStageFadeStartNode *node = task_set_task(task_layer4, battle_command_task_four_timed_actions);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x2C, 0);
        {
            BattleCommandStageFadeStartPayload *payload = node->unk24;
            payload->copy = *unkC;
        }
    } else {
        return 0;
    }

    return 1;
}

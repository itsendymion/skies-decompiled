typedef unsigned int u32;

typedef struct {
    char pad0[0xC];
    void *unkC;
} BattleCommandStageColorStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandStageColorStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandStageColorStartInner *unk24;
} BattleCommandStageColorStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandStageColorStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandStageColorStartArg1 *unk4;
    char pad8[0x4];
    void *unkC;
} BattleCommandStageColorStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandStageColorStartPayload *unk24;
} BattleCommandStageColorStartNode;

extern void *task_layer4;
extern BattleCommandStageColorStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_stage_color_task(void);
extern BattleCommandStageColorStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_stage_color_start(BattleCommandStageColorStartArg0 *arg0, BattleCommandStageColorStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandStageColorStartNode *node = task_set_task(task_layer4, battle_command_stage_color_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x10, 0);
        {
            BattleCommandStageColorStartPayload *payload = node->unk24;
            payload->unkC = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

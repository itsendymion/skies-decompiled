typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *unkC; } BattleCommandStageLightStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandStageLightStartInner;
typedef struct { char pad0[0x24]; BattleCommandStageLightStartInner *unk24; } BattleCommandStageLightStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandStageLightStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandStageLightStartArg1 *unk4;
    char pad8[0xE4];
    void *unkEC;
} BattleCommandStageLightStartPayload;
typedef struct { char pad0[0x24]; BattleCommandStageLightStartPayload *unk24; } BattleCommandStageLightStartNode;

extern void *task_layer4;
extern BattleCommandStageLightStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_stage_light_task(void);
extern BattleCommandStageLightStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_stage_light_start(BattleCommandStageLightStartArg0 *arg0, BattleCommandStageLightStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    void *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandStageLightStartNode *node = task_set_task(task_layer4, battle_command_stage_light_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0xF0, 0);
        {
            BattleCommandStageLightStartPayload *payload = node->unk24;
            payload->unkEC = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }
    return 1;
}

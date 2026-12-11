typedef unsigned int u32;

typedef struct { char bytes[0x1C]; } BattleCommandSetCommandStartCopy;
typedef struct { char pad0[0xC]; BattleCommandSetCommandStartCopy *unkC; } BattleCommandSetCommandStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandSetCommandStartInner;
typedef struct { char pad0[0x24]; BattleCommandSetCommandStartInner *unk24; } BattleCommandSetCommandStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandSetCommandStartGlobals;
typedef struct {
    char pad0[0x8];
    BattleCommandSetCommandStartArg1 *unk8;
    char padC[0x4];
    BattleCommandSetCommandStartCopy copy;
} BattleCommandSetCommandStartPayload;
typedef struct { char pad0[0x24]; BattleCommandSetCommandStartPayload *unk24; } BattleCommandSetCommandStartNode;

extern void *task_layer4;
extern BattleCommandSetCommandStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_set_command_task(void);
extern BattleCommandSetCommandStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_set_command_start(BattleCommandSetCommandStartArg0 *arg0, BattleCommandSetCommandStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandSetCommandStartCopy *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandSetCommandStartNode *node = task_set_task(task_layer4, battle_command_set_command_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x2C, 0);
        {
            BattleCommandSetCommandStartPayload *payload = node->unk24;
            payload->copy = *unkC;
            payload->unk8 = arg1;
        }
    } else {
        return 0;
    }
    return 1;
}

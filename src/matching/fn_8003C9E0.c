typedef unsigned int u32;

typedef struct {
    char bytes[0x38];
} BattleCommandColisionBoxStartCopy;

typedef struct {
    char pad0[0xC];
    BattleCommandColisionBoxStartCopy *unkC;
} BattleCommandColisionBoxStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandColisionBoxStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandColisionBoxStartInner *unk24;
} BattleCommandColisionBoxStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandColisionBoxStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandColisionBoxStartArg1 *unk4;
    char pad8[0x1C];
    BattleCommandColisionBoxStartCopy copy;
} BattleCommandColisionBoxStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandColisionBoxStartPayload *unk24;
} BattleCommandColisionBoxStartNode;

extern void *task_layer4;
extern BattleCommandColisionBoxStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_target_sweep_task(void);
extern BattleCommandColisionBoxStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_colision_box_start(BattleCommandColisionBoxStartArg0 *arg0, BattleCommandColisionBoxStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandColisionBoxStartCopy *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandColisionBoxStartNode *node = task_set_task(task_layer4, battle_target_sweep_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x5C, 0);
        {
            BattleCommandColisionBoxStartPayload *payload = node->unk24;
            payload->copy = *unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

typedef unsigned int u32;

typedef struct { char bytes[0x7C]; } BattleCommandTargetModelStartInnerCopy;
typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x84];
} BattleCommandTargetModelStartArg0Inner;
typedef struct { char pad0[0xC]; BattleCommandTargetModelStartArg0Inner *unkC; } BattleCommandTargetModelStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandTargetModelStartInner;
typedef struct { char pad0[0x24]; BattleCommandTargetModelStartInner *unk24; } BattleCommandTargetModelStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandTargetModelStartGlobals;
typedef struct { char bytes[0x4C]; } BattleCommandTargetModelStartSnapshot;
typedef struct {
    char pad0[0x8];
    BattleCommandTargetModelStartArg1 *unk8;
    char padC[0x4];
    BattleCommandTargetModelStartInnerCopy copy;
} BattleCommandTargetModelStartChildPayload;
typedef struct {
    BattleCommandTargetModelStartSnapshot snapshot;
    BattleCommandTargetModelStartChildPayload *unk4C;
} BattleCommandTargetModelStartPayload;
typedef struct { char pad0[0x24]; BattleCommandTargetModelStartPayload *unk24; } BattleCommandTargetModelStartNode;

extern void *task_layer4;
extern BattleCommandTargetModelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandTargetModelStartArg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandTargetModelStartSnapshot *arg1);
extern void battle_projectile_spawner_task(void);
extern BattleCommandTargetModelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_target_model_start(BattleCommandTargetModelStartArg0 *arg0, BattleCommandTargetModelStartArg1 *arg1) {
    BattleCommandTargetModelStartArg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandTargetModelStartSnapshot snapshot;
        BattleCommandTargetModelStartNode *node;
        BattleCommandTargetModelStartPayload *payload;
        BattleCommandTargetModelStartChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_projectile_spawner_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;
        payload->snapshot = snapshot;
        arena_allocate_filled(&payload->unk4C, 0x8C, 0);
        child = payload->unk4C;
        child->copy = *(BattleCommandTargetModelStartInnerCopy *)unkC;
        child->unk8 = arg1;
    } else {
        return 0;
    }

    return 1;
}

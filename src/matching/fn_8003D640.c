typedef unsigned int u32;

typedef struct { char bytes[0x1A8]; } BattleCommandStartEffectTaskInnerCopy;
typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x19C];
} BattleCommandStartEffectTaskArg0Inner;
typedef struct { char pad0[0xC]; BattleCommandStartEffectTaskArg0Inner *unkC; } BattleCommandStartEffectTaskArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandStartEffectTaskInner;
typedef struct { char pad0[0x24]; BattleCommandStartEffectTaskInner *unk24; } BattleCommandStartEffectTaskArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandStartEffectTaskGlobals;
typedef struct { char bytes[0x4C]; } BattleCommandStartEffectTaskSnapshot;
typedef struct {
    char pad0[0x4];
    BattleCommandStartEffectTaskArg1 *unk4;
    char pad8[0x14];
    BattleCommandStartEffectTaskInnerCopy copy;
} BattleCommandStartEffectTaskChildPayload;
typedef struct {
    BattleCommandStartEffectTaskSnapshot snapshot;
    BattleCommandStartEffectTaskChildPayload *unk4C;
} BattleCommandStartEffectTaskPayload;
typedef struct { char pad0[0x24]; BattleCommandStartEffectTaskPayload *unk24; } BattleCommandStartEffectTaskNode;

extern void *task_layer4;
extern BattleCommandStartEffectTaskGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandStartEffectTaskArg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandStartEffectTaskSnapshot *arg1);
extern void battle_command_effect_model_task(void);
extern BattleCommandStartEffectTaskNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_start_effect_task(BattleCommandStartEffectTaskArg0 *arg0, BattleCommandStartEffectTaskArg1 *arg1) {
    BattleCommandStartEffectTaskArg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandStartEffectTaskSnapshot snapshot;
        BattleCommandStartEffectTaskNode *node;
        BattleCommandStartEffectTaskPayload *payload;
        BattleCommandStartEffectTaskChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_command_effect_model_task);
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
        arena_allocate_filled(&payload->unk4C, 0x1C4, 0);
        child = payload->unk4C;
        child->copy = *(BattleCommandStartEffectTaskInnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

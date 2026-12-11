typedef unsigned int u32;

typedef struct { char bytes[0x90]; } BattleCommandFadeModelStartInnerCopy;
typedef struct { char pad0[0x8]; int unk8; char padC[0x84]; } BattleCommandFadeModelStartArg0Inner;
typedef struct { char pad0[0xC]; BattleCommandFadeModelStartArg0Inner *unkC; } BattleCommandFadeModelStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandFadeModelStartInner;
typedef struct { char pad0[0x24]; BattleCommandFadeModelStartInner *unk24; } BattleCommandFadeModelStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandFadeModelStartGlobals;
typedef struct { char bytes[0x4C]; } BattleCommandFadeModelStartSnapshot;
typedef struct {
    char pad0[0x4];
    BattleCommandFadeModelStartArg1 *unk4;
    char pad8[0x14];
    BattleCommandFadeModelStartInnerCopy copy;
} BattleCommandFadeModelStartChildPayload;
typedef struct {
    BattleCommandFadeModelStartSnapshot snapshot;
    BattleCommandFadeModelStartChildPayload *unk4C;
} BattleCommandFadeModelStartPayload;
typedef struct { char pad0[0x24]; BattleCommandFadeModelStartPayload *unk24; } BattleCommandFadeModelStartNode;

extern void *task_layer4;
extern BattleCommandFadeModelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandFadeModelStartArg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandFadeModelStartSnapshot *arg1);
extern void battle_model_projectile_task(void);
extern BattleCommandFadeModelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_fade_model_start(BattleCommandFadeModelStartArg0 *arg0, BattleCommandFadeModelStartArg1 *arg1) {
    BattleCommandFadeModelStartArg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandFadeModelStartSnapshot snapshot;
        BattleCommandFadeModelStartNode *node;
        BattleCommandFadeModelStartPayload *payload;
        BattleCommandFadeModelStartChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_model_projectile_task);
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
        arena_allocate_filled(&payload->unk4C, 0xAC, 0);
        child = payload->unk4C;
        child->copy = *(BattleCommandFadeModelStartInnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

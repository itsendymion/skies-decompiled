typedef unsigned int u32;

typedef struct { char bytes[0x164]; } BattleCommandSparcModelStartInnerCopy;
typedef struct { char pad0[0x8]; int unk8; char padC[0x84]; } BattleCommandSparcModelStartArg0Inner;
typedef struct { char pad0[0xC]; BattleCommandSparcModelStartArg0Inner *unkC; } BattleCommandSparcModelStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandSparcModelStartInner;
typedef struct { char pad0[0x24]; BattleCommandSparcModelStartInner *unk24; } BattleCommandSparcModelStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandSparcModelStartGlobals;
typedef struct { char bytes[0x4C]; } BattleCommandSparcModelStartSnapshot;
typedef struct {
    char pad0[0x4];
    BattleCommandSparcModelStartArg1 *unk4;
    char pad8[0x20];
    BattleCommandSparcModelStartInnerCopy copy;
} BattleCommandSparcModelStartChildPayload;
typedef struct {
    BattleCommandSparcModelStartSnapshot snapshot;
    BattleCommandSparcModelStartChildPayload *unk4C;
} BattleCommandSparcModelStartPayload;
typedef struct { char pad0[0x24]; BattleCommandSparcModelStartPayload *unk24; } BattleCommandSparcModelStartNode;

extern void *task_layer4;
extern BattleCommandSparcModelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandSparcModelStartArg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandSparcModelStartSnapshot *arg1);
extern void battle_particle_burst_emitter_task(void);
extern BattleCommandSparcModelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_sparc_model_start(BattleCommandSparcModelStartArg0 *arg0, BattleCommandSparcModelStartArg1 *arg1) {
    BattleCommandSparcModelStartArg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandSparcModelStartSnapshot snapshot;
        BattleCommandSparcModelStartNode *node;
        BattleCommandSparcModelStartPayload *payload;
        BattleCommandSparcModelStartChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_particle_burst_emitter_task);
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
        arena_allocate_filled(&payload->unk4C, 0x18C, 0);
        child = payload->unk4C;
        child->copy = *(BattleCommandSparcModelStartInnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

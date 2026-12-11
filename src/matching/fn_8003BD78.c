typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } BattleCommandPolywallStartOwner;
typedef struct { char pad0[0xC]; BattleCommandPolywallStartOwner *unkC; } BattleCommandPolywallStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandPolywallStartInner;
typedef struct { char pad0[0x24]; BattleCommandPolywallStartInner *unk24; } BattleCommandPolywallStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandPolywallStartGlobals;
typedef struct { char pad0[0x4C]; } BattleCommandPolywallStartCopy;
typedef struct {
    char pad0[0x8];
    BattleCommandPolywallStartArg1 *unk8;
    char padC[0x44];
    BattleCommandPolywallStartOwner *unk50;
} BattleCommandPolywallStartChild;
typedef struct {
    BattleCommandPolywallStartCopy copy;
    BattleCommandPolywallStartChild *unk4C;
} BattleCommandPolywallStartPayload;
typedef struct { char pad0[0x24]; BattleCommandPolywallStartPayload *unk24; } BattleCommandPolywallStartNode;

extern void *task_layer4;
extern BattleCommandPolywallStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandPolywallStartCopy *arg1);
extern void battle_four_point_quad_task(void);
extern BattleCommandPolywallStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_polywall_start(BattleCommandPolywallStartArg0 *arg0, BattleCommandPolywallStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandPolywallStartOwner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandPolywallStartCopy copy;
        BattleCommandPolywallStartNode *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_four_point_quad_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandPolywallStartPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x54, 0);
            {
                BattleCommandPolywallStartChild *child = payload->unk4C;
                child->unk50 = unkC;
                child->unk8 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

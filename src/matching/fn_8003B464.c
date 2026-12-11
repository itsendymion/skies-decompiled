typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } BattleCommandUpsmokeExStartOwner;
typedef struct { char pad0[0xC]; BattleCommandUpsmokeExStartOwner *unkC; } BattleCommandUpsmokeExStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandUpsmokeExStartInner;
typedef struct { char pad0[0x24]; BattleCommandUpsmokeExStartInner *unk24; } BattleCommandUpsmokeExStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandUpsmokeExStartGlobals;
typedef struct { char pad0[0x4C]; } BattleCommandUpsmokeExStartCopy;
typedef struct {
    char pad0[0x4];
    BattleCommandUpsmokeExStartArg1 *unk4;
    char pad8[0x84];
    BattleCommandUpsmokeExStartOwner *unk8C;
} BattleCommandUpsmokeExStartChild;
typedef struct {
    BattleCommandUpsmokeExStartCopy copy;
    BattleCommandUpsmokeExStartChild *unk4C;
} BattleCommandUpsmokeExStartPayload;
typedef struct { char pad0[0x24]; BattleCommandUpsmokeExStartPayload *unk24; } BattleCommandUpsmokeExStartNode;

extern void *task_layer4;
extern BattleCommandUpsmokeExStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandUpsmokeExStartCopy *arg1);
extern void battle_particle_group_spawn_two_level(void);
extern BattleCommandUpsmokeExStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_upsmoke_ex_start(BattleCommandUpsmokeExStartArg0 *arg0, BattleCommandUpsmokeExStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandUpsmokeExStartOwner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandUpsmokeExStartCopy copy;
        BattleCommandUpsmokeExStartNode *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_particle_group_spawn_two_level);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandUpsmokeExStartPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x90, 0);
            {
                BattleCommandUpsmokeExStartChild *child = payload->unk4C;
                child->unk8C = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

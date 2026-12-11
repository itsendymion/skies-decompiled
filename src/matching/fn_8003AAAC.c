typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } BattleCommandThunderStartOwner;
typedef struct { char pad0[0xC]; BattleCommandThunderStartOwner *unkC; } BattleCommandThunderStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandThunderStartInner;
typedef struct { char pad0[0x24]; BattleCommandThunderStartInner *unk24; } BattleCommandThunderStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandThunderStartGlobals;
typedef struct { char pad0[0x4C]; } BattleCommandThunderStartCopy;
typedef struct {
    char pad0[0x4];
    BattleCommandThunderStartArg1 *unk4;
    char pad8[0x34];
    BattleCommandThunderStartOwner *unk3C;
} BattleCommandThunderStartChild;
typedef struct {
    BattleCommandThunderStartCopy copy;
    BattleCommandThunderStartChild *unk4C;
} BattleCommandThunderStartPayload;
typedef struct { char pad0[0x24]; BattleCommandThunderStartPayload *unk24; } BattleCommandThunderStartNode;

extern void *task_layer4;
extern BattleCommandThunderStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandThunderStartCopy *arg1);
extern void battle_beam_effect_task(void);
extern BattleCommandThunderStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_thunder_start(BattleCommandThunderStartArg0 *arg0, BattleCommandThunderStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandThunderStartOwner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandThunderStartCopy copy;
        BattleCommandThunderStartNode *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_beam_effect_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandThunderStartPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x40, 0);
            {
                BattleCommandThunderStartChild *child = payload->unk4C;
                child->unk3C = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

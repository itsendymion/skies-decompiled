typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandUpsmokeDxStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandUpsmokeDxStartResource *unkC;
} BattleCommandUpsmokeDxStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandUpsmokeDxStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandUpsmokeDxStartInner *unk24;
} BattleCommandUpsmokeDxStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandUpsmokeDxStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandUpsmokeDxStartCopy;

typedef struct {
    char pad0[0x8];
    BattleCommandUpsmokeDxStartArg1 *unk8;
    char padC[0x4];
    BattleCommandUpsmokeDxStartResource *unk10;
} BattleCommandUpsmokeDxStartChild;

typedef struct {
    BattleCommandUpsmokeDxStartCopy copy;
    BattleCommandUpsmokeDxStartChild *unk4C;
} BattleCommandUpsmokeDxStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandUpsmokeDxStartPayload *unk24;
} BattleCommandUpsmokeDxStartNode;

extern void *task_layer4;
extern BattleCommandUpsmokeDxStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandUpsmokeDxStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandUpsmokeDxStartCopy *arg1);
extern void battle_command_particle_burst_task(void);
extern BattleCommandUpsmokeDxStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x4A "UPSMOKE DX" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_particle_burst_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_upsmoke_dx_start(BattleCommandUpsmokeDxStartArg0 *arg0, BattleCommandUpsmokeDxStartArg1 *arg1) {
    BattleCommandUpsmokeDxStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandUpsmokeDxStartCopy copy;
        BattleCommandUpsmokeDxStartNode *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(resource->unk8, &copy);
        node = task_set_task(task_layer4, battle_command_particle_burst_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandUpsmokeDxStartPayload *payload = node->unk24;
            BattleCommandUpsmokeDxStartChild *child;

            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x14, 0);
            child = payload->unk4C;
            child->unk10 = resource;
            child->unk8 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

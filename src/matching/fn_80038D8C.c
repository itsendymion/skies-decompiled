typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandPutmodelSpStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandPutmodelSpStartResource *unkC;
} BattleCommandPutmodelSpStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandPutmodelSpStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandPutmodelSpStartInner *unk24;
} BattleCommandPutmodelSpStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandPutmodelSpStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandPutmodelSpStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandPutmodelSpStartArg1 *unk4;
    char pad8[0x60];
    BattleCommandPutmodelSpStartResource *unk68;
} BattleCommandPutmodelSpStartChild;

typedef struct {
    BattleCommandPutmodelSpStartCopy copy;
    BattleCommandPutmodelSpStartChild *unk4C;
} BattleCommandPutmodelSpStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandPutmodelSpStartPayload *unk24;
} BattleCommandPutmodelSpStartNode;

extern void *task_layer4;
extern BattleCommandPutmodelSpStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandPutmodelSpStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandPutmodelSpStartCopy *arg1);
extern void battle_attached_effect_task(void);
extern BattleCommandPutmodelSpStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x48 "PUTMODEL SP" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_attached_effect_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_putmodel_sp_start(BattleCommandPutmodelSpStartArg0 *arg0, BattleCommandPutmodelSpStartArg1 *arg1) {
    BattleCommandPutmodelSpStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandPutmodelSpStartCopy copy;
        BattleCommandPutmodelSpStartNode *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(resource->unk8, &copy);
        node = task_set_task(task_layer4, battle_attached_effect_task);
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
            BattleCommandPutmodelSpStartPayload *payload = node->unk24;
            BattleCommandPutmodelSpStartChild *child;

            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x6C, 0);
            child = payload->unk4C;
            child->unk68 = resource;
            child->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

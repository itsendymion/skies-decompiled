typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandTexcopymodelStartOwner;

typedef struct {
    char pad0[0xC];
    BattleCommandTexcopymodelStartOwner *unkC;
} BattleCommandTexcopymodelStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandTexcopymodelStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandTexcopymodelStartInner *unk24;
} BattleCommandTexcopymodelStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandTexcopymodelStartGlobals;

typedef struct {
    char pad0[0x4C];
} BattleCommandTexcopymodelStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandTexcopymodelStartArg1 *unk4;
    char pad8[0xC];
    BattleCommandTexcopymodelStartCopy copy;
    void *unk60;
} BattleCommandTexcopymodelStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandTexcopymodelStartPayload *unk24;
} BattleCommandTexcopymodelStartNode;

extern void *task_layer4;
extern BattleCommandTexcopymodelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandTexcopymodelStartCopy *arg1);
extern void battle_command_copy_texture_task(void);
extern BattleCommandTexcopymodelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x43 "TEXCOPYMODEL" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_copy_texture_task task with a 0x64-byte payload and returns 1; else 0.
 */
int battle_command_texcopymodel_start(BattleCommandTexcopymodelStartArg0 *arg0, BattleCommandTexcopymodelStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandTexcopymodelStartOwner *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandTexcopymodelStartCopy copy;
        BattleCommandTexcopymodelStartNode *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_command_copy_texture_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x64, 0);
        {
            BattleCommandTexcopymodelStartPayload *payload = node->unk24;
            payload->copy = copy;
            payload->unk60 = unkC;
            payload->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

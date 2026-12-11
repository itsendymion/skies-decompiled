typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandPutmodelStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandPutmodelStartResource *unkC;
} BattleCommandPutmodelStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandPutmodelStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandPutmodelStartInner *unk24;
} BattleCommandPutmodelStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandPutmodelStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandPutmodelStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandPutmodelStartArg1 *unk4;
    char pad8[0x60];
    BattleCommandPutmodelStartResource *unk68;
} BattleCommandPutmodelStartChild;

typedef struct {
    BattleCommandPutmodelStartCopy copy;
    BattleCommandPutmodelStartChild *unk4C;
} BattleCommandPutmodelStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandPutmodelStartPayload *unk24;
} BattleCommandPutmodelStartNode;

extern void *task_layer4;
extern BattleCommandPutmodelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandPutmodelStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandPutmodelStartCopy *arg1);
extern void battle_configured_effect_model_task(void);
extern BattleCommandPutmodelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_putmodel_start(BattleCommandPutmodelStartArg0 *arg0, BattleCommandPutmodelStartArg1 *arg1) {
    BattleCommandPutmodelStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandPutmodelStartCopy copy;
        BattleCommandPutmodelStartNode *node;

        battle_model_reference_load_by_id(resource->unk8, &copy);
        node = task_set_task(task_layer4, battle_configured_effect_model_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandPutmodelStartPayload *payload = node->unk24;
            BattleCommandPutmodelStartChild *child;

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

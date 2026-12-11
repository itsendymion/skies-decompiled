typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandCharashadowStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandCharashadowStartResource *unkC;
} BattleCommandCharashadowStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandCharashadowStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandCharashadowStartInner *unk24;
} BattleCommandCharashadowStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandCharashadowStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandCharashadowStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandCharashadowStartArg1 *unk4;
    char pad8[0x10];
    BattleCommandCharashadowStartResource *unk18;
} BattleCommandCharashadowStartChild;

typedef struct {
    BattleCommandCharashadowStartCopy copy;
    BattleCommandCharashadowStartChild *unk4C;
} BattleCommandCharashadowStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandCharashadowStartPayload *unk24;
} BattleCommandCharashadowStartNode;

extern void *task_layer4;
extern BattleCommandCharashadowStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandCharashadowStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandCharashadowStartCopy *arg1);
extern void battle_command_charashadow_task(void);
extern BattleCommandCharashadowStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_charashadow_start(BattleCommandCharashadowStartArg0 *arg0, BattleCommandCharashadowStartArg1 *arg1) {
    BattleCommandCharashadowStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandCharashadowStartCopy copy;
        BattleCommandCharashadowStartNode *node;

        battle_model_reference_load_by_id(resource->unk8, &copy);
        node = task_set_task(task_layer4, battle_command_charashadow_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        battle_state.unk1C4--;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandCharashadowStartPayload *payload = node->unk24;
            BattleCommandCharashadowStartChild *child;

            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x1C, 0);
            child = payload->unk4C;
            child->unk18 = resource;
            child->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

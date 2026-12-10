typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} Fn8003AF7CResource;

typedef struct {
    char pad0[0xC];
    Fn8003AF7CResource *unkC;
} Fn8003AF7CArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} Fn8003AF7CInner;

typedef struct {
    char pad0[0x24];
    Fn8003AF7CInner *unk24;
} Fn8003AF7CArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Fn8003AF7CGlobals;

typedef struct {
    unsigned int words[0x13];
} Fn8003AF7CCopy;

typedef struct {
    char pad0[0x4];
    Fn8003AF7CArg1 *unk4;
    char pad8[0x60];
    Fn8003AF7CResource *unk68;
} Fn8003AF7CChild;

typedef struct {
    Fn8003AF7CCopy copy;
    Fn8003AF7CChild *unk4C;
} Fn8003AF7CPayload;

typedef struct {
    char pad0[0x24];
    Fn8003AF7CPayload *unk24;
} Fn8003AF7CNode;

extern void *task_layer4;
extern Fn8003AF7CGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003AF7CResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, Fn8003AF7CCopy *arg1);
extern void battle_configured_effect_model_task(void);
extern Fn8003AF7CNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_putmodel_start(Fn8003AF7CArg0 *arg0, Fn8003AF7CArg1 *arg1) {
    Fn8003AF7CResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        Fn8003AF7CCopy copy;
        Fn8003AF7CNode *node;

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
            Fn8003AF7CPayload *payload = node->unk24;
            Fn8003AF7CChild *child;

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

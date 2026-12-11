typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int words[0xC];
} BattleCommandStartModelTaskBlock;

typedef struct {
    BattleCommandStartModelTaskBlock block;
    char pad30[0x1C];
    u8 *unk4C;
} BattleCommandStartModelTaskResource;

typedef struct {
    char pad0[0xC];
    BattleCommandStartModelTaskResource *unkC;
} BattleCommandStartModelTaskArg0;

typedef struct {
    char pad0[0x10];
    char *name10;
    char pad14[0x38];
    u8 *unk4C;
} BattleCommandStartModelTaskHeader;

typedef struct {
    char pad0[0x24];
    BattleCommandStartModelTaskHeader *unk24;
} BattleCommandStartModelTaskArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandStartModelTaskGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandStartModelTaskCopy;

typedef struct {
    char pad0[0x8];
    BattleCommandStartModelTaskArg1 *unk8;
    char padC[0xC];
    BattleCommandStartModelTaskBlock block18;
} BattleCommandStartModelTaskChild;

typedef struct {
    BattleCommandStartModelTaskCopy copy;
    BattleCommandStartModelTaskChild *unk4C;
} BattleCommandStartModelTaskPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandStartModelTaskPayload *unk24;
} BattleCommandStartModelTaskNode;

extern void *task_layer4;
extern BattleCommandStartModelTaskGlobals battle_state;

extern int battle_command_params_apply_to_actor(BattleCommandStartModelTaskResource *arg0, void *arg1);
extern s8 battle_name_classify_six_pairs(char *name);
extern s8 battle_active_byte_value_normalised(u8 kind);
extern void fn_8025CB24(char *buffer, char *format, ...);
extern void battle_parse_save_command_name(char *name, u32 *handle);
extern void battle_model_reference_load_by_id(u32 arg0, BattleCommandStartModelTaskCopy *arg1);
extern void battle_attachment_model_task(void);
extern BattleCommandStartModelTaskNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/* The translation unit's shared task registration check. It stays a plain
 * static function (inlined at its single call here) so that its two pooled
 * diagnostics precede this function's own format strings, as they do in the
 * retail string pool; the function selector retains only battle_command_start_model_task. */
static BattleCommandStartModelTaskNode *set_task(void *list, void (*handler)(void))
{
    BattleCommandStartModelTaskNode *node = task_set_task(list, handler);

    if (node == 0) {
        debug_print_compiled_out("Error: tasSetTask");
    }
    if (((u32)node & 0x1F) != 0) {
        debug_print_compiled_out("Error: tasSetTask align");
    }
    return node;
}

static inline int fn_8003d2e4_body(BattleCommandStartModelTaskArg0 *arg0, BattleCommandStartModelTaskArg1 *arg1)
{
    BattleCommandStartModelTaskResource *resource;
    u8 *unk4C;

    resource = arg0->unkC;
    unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandStartModelTaskCopy copy;
        BattleCommandStartModelTaskNode *node;
        char name[0x20];
        u32 handle;
        s8 level;
        s8 kind;
        int id;

        level = battle_name_classify_six_pairs(arg1->unk24->name10 + 0xC);
        kind = battle_active_byte_value_normalised(unk4C[0]);
        id = resource->block.words[2];
        if (id % 10 == 0) {
            fn_8025CB24(name, "E99%02d%02d0", level, kind);
            battle_parse_save_command_name(name, &handle);
            battle_model_reference_load_by_id(handle, &copy);
        } else if (kind == 0x10 || kind == 0x11) {
            fn_8025CB24(name, "E99%02d%02d1", level, kind);
            battle_parse_save_command_name(name, &handle);
            battle_model_reference_load_by_id(handle, &copy);
        } else {
            battle_model_reference_load_by_id(id, &copy);
        }
        node = set_task(task_layer4, battle_attachment_model_task);

        battle_state.unk1C4++;
        battle_state.unk1C4--;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            BattleCommandStartModelTaskPayload *payload = node->unk24;
            BattleCommandStartModelTaskChild *child;

            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x50, 0);
            child = payload->unk4C;
            child->block18 = resource->block;
            child->unk8 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

int battle_command_start_model_task(BattleCommandStartModelTaskArg0 *arg0, BattleCommandStartModelTaskArg1 *arg1)
{
    return fn_8003d2e4_body(arg0, arg1);
}

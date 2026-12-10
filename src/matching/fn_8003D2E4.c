typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int words[0xC];
} Fn8003D2E4Block;

typedef struct {
    Fn8003D2E4Block block;
    char pad30[0x1C];
    u8 *unk4C;
} Fn8003D2E4Resource;

typedef struct {
    char pad0[0xC];
    Fn8003D2E4Resource *unkC;
} Fn8003D2E4Arg0;

typedef struct {
    char pad0[0x10];
    char *name10;
    char pad14[0x38];
    u8 *unk4C;
} Fn8003D2E4Header;

typedef struct {
    char pad0[0x24];
    Fn8003D2E4Header *unk24;
} Fn8003D2E4Arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Fn8003D2E4Globals;

typedef struct {
    unsigned int words[0x13];
} Fn8003D2E4Copy;

typedef struct {
    char pad0[0x8];
    Fn8003D2E4Arg1 *unk8;
    char padC[0xC];
    Fn8003D2E4Block block18;
} Fn8003D2E4Child;

typedef struct {
    Fn8003D2E4Copy copy;
    Fn8003D2E4Child *unk4C;
} Fn8003D2E4Payload;

typedef struct {
    char pad0[0x24];
    Fn8003D2E4Payload *unk24;
} Fn8003D2E4Node;

extern void *task_layer4;
extern Fn8003D2E4Globals battle_state;

extern int battle_command_params_apply_to_actor(Fn8003D2E4Resource *arg0, void *arg1);
extern s8 battle_name_classify_six_pairs(char *name);
extern s8 battle_active_byte_value_normalised(u8 kind);
extern void fn_8025CB24(char *buffer, char *format, ...);
extern void battle_parse_save_command_name(char *name, u32 *handle);
extern void battle_model_reference_load_by_id(u32 arg0, Fn8003D2E4Copy *arg1);
extern void battle_attachment_model_task(void);
extern Fn8003D2E4Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/* The translation unit's shared task registration check. It stays a plain
 * static function (inlined at its single call here) so that its two pooled
 * diagnostics precede this function's own format strings, as they do in the
 * retail string pool; the function selector retains only battle_command_start_model_task. */
static Fn8003D2E4Node *set_task(void *list, void (*handler)(void))
{
    Fn8003D2E4Node *node = task_set_task(list, handler);

    if (node == 0) {
        debug_print_compiled_out("Error: tasSetTask");
    }
    if (((u32)node & 0x1F) != 0) {
        debug_print_compiled_out("Error: tasSetTask align");
    }
    return node;
}

static inline int fn_8003d2e4_body(Fn8003D2E4Arg0 *arg0, Fn8003D2E4Arg1 *arg1)
{
    Fn8003D2E4Resource *resource;
    u8 *unk4C;

    resource = arg0->unkC;
    unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        Fn8003D2E4Copy copy;
        Fn8003D2E4Node *node;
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
            Fn8003D2E4Payload *payload = node->unk24;
            Fn8003D2E4Child *child;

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

int battle_command_start_model_task(Fn8003D2E4Arg0 *arg0, Fn8003D2E4Arg1 *arg1)
{
    return fn_8003d2e4_body(arg0, arg1);
}

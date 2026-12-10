typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} Fn8003AE54Resource;

typedef struct {
    char pad0[0xC];
    Fn8003AE54Resource *unkC;
} Fn8003AE54Arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} Fn8003AE54Inner;

typedef struct {
    char pad0[0x24];
    Fn8003AE54Inner *unk24;
} Fn8003AE54Arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Fn8003AE54Globals;

typedef struct {
    unsigned int words[0x13];
} Fn8003AE54Copy;

typedef struct {
    char pad0[0x4];
    Fn8003AE54Arg1 *unk4;
    char pad8[0x10];
    Fn8003AE54Resource *unk18;
} Fn8003AE54Child;

typedef struct {
    Fn8003AE54Copy copy;
    Fn8003AE54Child *unk4C;
} Fn8003AE54Payload;

typedef struct {
    char pad0[0x24];
    Fn8003AE54Payload *unk24;
} Fn8003AE54Node;

extern void *task_layer4;
extern Fn8003AE54Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003AE54Resource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, Fn8003AE54Copy *arg1);
extern void battle_command_charashadow_task(void);
extern Fn8003AE54Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_charashadow_start(Fn8003AE54Arg0 *arg0, Fn8003AE54Arg1 *arg1) {
    Fn8003AE54Resource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        Fn8003AE54Copy copy;
        Fn8003AE54Node *node;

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
            Fn8003AE54Payload *payload = node->unk24;
            Fn8003AE54Child *child;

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

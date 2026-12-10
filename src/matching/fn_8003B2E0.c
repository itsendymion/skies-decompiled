typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
    char padC[0x8];
    short unk14;
    short unk16;
    char pad18[0x10];
    short unk28;
    short unk2A;
    char pad2C[0x20];
} Fn8003B2E0Resource;

typedef struct {
    char pad0[0xC];
    Fn8003B2E0Resource *unkC;
} Fn8003B2E0Arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} Fn8003B2E0Inner;

typedef struct {
    char pad0[0x24];
    Fn8003B2E0Inner *unk24;
} Fn8003B2E0Arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Fn8003B2E0Globals;

typedef struct {
    unsigned int words[0x13];
} Fn8003B2E0Copy;

typedef struct {
    char pad0[0x4];
    Fn8003B2E0Arg1 *unk4;
    char pad8[0x18];
    Fn8003B2E0Resource copy;
} Fn8003B2E0Child;

typedef struct {
    Fn8003B2E0Copy copy;
    Fn8003B2E0Child *unk4C;
} Fn8003B2E0Payload;

typedef struct {
    char pad0[0x24];
    Fn8003B2E0Payload *unk24;
} Fn8003B2E0Node;

extern void *task_layer4;
extern Fn8003B2E0Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003B2E0Resource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, Fn8003B2E0Copy *arg1);
extern void battle_drifting_animated_sprite_task(void);
extern Fn8003B2E0Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_upsmoke_start(Fn8003B2E0Arg0 *arg0, Fn8003B2E0Arg1 *arg1) {
    short index;
    Fn8003B2E0Resource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        Fn8003B2E0Copy copy;
        battle_model_reference_load_by_id(resource->unk8, &copy);
        for (index = 0; index < resource->unk28; index++) {
            Fn8003B2E0Node *node;

            node = task_set_task(task_layer4, battle_drifting_animated_sprite_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            arena_allocate_filled(&node->unk24, 0x58, 0);
            {
                Fn8003B2E0Payload *payload = node->unk24;
                Fn8003B2E0Child *child;

                payload->copy = copy;
                arena_allocate_filled(&payload->unk4C, 0x6C, 0);
                child = payload->unk4C;
                child->copy = *resource;
                child->copy.unk14 += index * resource->unk2A;
                child->copy.unk16 += index * resource->unk2A;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
    char padC[0x8];
    short unk14;
    short unk16;
    char pad18[0x12];
    short unk2A;
    short unk2C;
    char pad2E[0x12E];
} Fn8003B884Resource;

typedef struct {
    char pad0[0xC];
    Fn8003B884Resource *unkC;
} Fn8003B884Arg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} Fn8003B884Inner;

typedef struct {
    char pad0[0x24];
    Fn8003B884Inner *unk24;
} Fn8003B884Arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Fn8003B884Globals;

typedef struct {
    unsigned int words[0x13];
} Fn8003B884Copy;

typedef struct {
    short unk0;
    short unk2;
    char pad4[0x4];
    Fn8003B884Arg1 *unk8;
    char padC[0x1C];
    Fn8003B884Resource copy;
} Fn8003B884Child;

typedef struct {
    Fn8003B884Copy copy;
    Fn8003B884Child *unk4C;
} Fn8003B884Payload;

typedef struct {
    char pad0[0x24];
    Fn8003B884Payload *unk24;
} Fn8003B884Node;

extern void *task_layer4;
extern Fn8003B884Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003B884Resource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, Fn8003B884Copy *arg1);
extern void battle_sprite_ring_rotating_task(void);
extern Fn8003B884Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_smoke_start(Fn8003B884Arg0 *arg0, Fn8003B884Arg1 *arg1) {
    short index;
    Fn8003B884Resource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        Fn8003B884Copy copy;
        battle_model_reference_load_by_id(resource->unk8, &copy);
        for (index = 0; index < resource->unk2A; index++) {
            Fn8003B884Node *node;

            node = task_set_task(task_layer4, battle_sprite_ring_rotating_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            arena_allocate_filled(&node->unk24, 0x58, 0);
            {
                Fn8003B884Payload *payload = node->unk24;
                Fn8003B884Child *child;

                payload->copy = copy;
                arena_allocate_filled(&payload->unk4C, 0x184, 0);
                child = payload->unk4C;
                child->copy = *resource;
                child->unk8 = arg1;
                child->unk0 = resource->unk14 + index * resource->unk2C;
                child->unk2 = resource->unk16 + index * resource->unk2C;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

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
    char pad2E[0x2A];
} BattleCommandUpcircleexStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandUpcircleexStartResource *unkC;
} BattleCommandUpcircleexStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandUpcircleexStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandUpcircleexStartInner *unk24;
} BattleCommandUpcircleexStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandUpcircleexStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandUpcircleexStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandUpcircleexStartArg1 *unk4;
    char pad8[0x1C];
    BattleCommandUpcircleexStartResource copy;
} BattleCommandUpcircleexStartChild;

typedef struct {
    BattleCommandUpcircleexStartCopy copy;
    BattleCommandUpcircleexStartChild *unk4C;
} BattleCommandUpcircleexStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandUpcircleexStartPayload *unk24;
} BattleCommandUpcircleexStartNode;

extern void *task_layer4;
extern BattleCommandUpcircleexStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandUpcircleexStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandUpcircleexStartCopy *arg1);
extern void battle_animated_sprite_ring_task(void);
extern BattleCommandUpcircleexStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_upcircleex_start(BattleCommandUpcircleexStartArg0 *arg0, BattleCommandUpcircleexStartArg1 *arg1) {
    short index;
    BattleCommandUpcircleexStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandUpcircleexStartCopy copy;
        battle_model_reference_load_by_id(resource->unk8, &copy);
        for (index = 0; index < resource->unk2A; index++) {
            BattleCommandUpcircleexStartNode *node;

            node = task_set_task(task_layer4, battle_animated_sprite_ring_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            arena_allocate_filled(&node->unk24, 0x58, 0);
            {
                BattleCommandUpcircleexStartPayload *payload = node->unk24;
                BattleCommandUpcircleexStartChild *child;

                payload->copy = copy;
                arena_allocate_filled(&payload->unk4C, 0x7C, 0);
                child = payload->unk4C;
                child->copy = *resource;
                child->copy.unk14 += index * resource->unk2C;
                child->copy.unk16 += index * resource->unk2C;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

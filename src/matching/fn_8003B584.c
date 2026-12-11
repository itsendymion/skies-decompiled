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
    char pad2C[0x18];
} BattleCommandUpcircleStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandUpcircleStartResource *unkC;
} BattleCommandUpcircleStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandUpcircleStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandUpcircleStartInner *unk24;
} BattleCommandUpcircleStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandUpcircleStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandUpcircleStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandUpcircleStartArg1 *unk4;
    char pad8[0x8];
    BattleCommandUpcircleStartResource copy;
} BattleCommandUpcircleStartChild;

typedef struct {
    BattleCommandUpcircleStartCopy copy;
    BattleCommandUpcircleStartChild *unk4C;
} BattleCommandUpcircleStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandUpcircleStartPayload *unk24;
} BattleCommandUpcircleStartNode;

extern void *task_layer4;
extern BattleCommandUpcircleStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandUpcircleStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandUpcircleStartCopy *arg1);
extern void battle_rising_sprite_ring_task(void);
extern BattleCommandUpcircleStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_upcircle_start(BattleCommandUpcircleStartArg0 *arg0, BattleCommandUpcircleStartArg1 *arg1) {
    short index;
    BattleCommandUpcircleStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandUpcircleStartCopy copy;
        battle_model_reference_load_by_id(resource->unk8, &copy);
        for (index = 0; index < resource->unk28; index++) {
            BattleCommandUpcircleStartNode *node;

            node = task_set_task(task_layer4, battle_rising_sprite_ring_task);
            if (node == 0) {
                debug_print_compiled_out(battle_task_null_message);
            }

            if (((u32)node & 0x1F) != 0) {
                debug_print_compiled_out(battle_task_misaligned_message);
            }

            battle_state.unk1C4++;
            arena_allocate_filled(&node->unk24, 0x58, 0);
            {
                BattleCommandUpcircleStartPayload *payload = node->unk24;
                BattleCommandUpcircleStartChild *child;

                payload->copy = copy;
                arena_allocate_filled(&payload->unk4C, 0x54, 0);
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

typedef unsigned int u32;

typedef struct {
    char bytes[0x11C];
} BattleCommandFacechangeStartInner_copy;

typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x110];
} BattleCommandFacechangeStartArg0_inner;

typedef struct {
    char pad0[0xC];
    BattleCommandFacechangeStartArg0_inner *unkC;
} BattleCommandFacechangeStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandFacechangeStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandFacechangeStartInner *unk24;
} BattleCommandFacechangeStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandFacechangeStartGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandFacechangeStartSnapshot;

typedef struct {
    char pad0[0x4];
    BattleCommandFacechangeStartArg1 *unk4;
    BattleCommandFacechangeStartInner_copy copy;
} BattleCommandFacechangeStartChild_payload;

typedef struct {
    BattleCommandFacechangeStartSnapshot snapshot;
    BattleCommandFacechangeStartChild_payload *unk4C;
} BattleCommandFacechangeStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandFacechangeStartPayload *unk24;
} BattleCommandFacechangeStartNode;

extern void *task_layer4;
extern BattleCommandFacechangeStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandFacechangeStartArg0_inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandFacechangeStartSnapshot *arg1);
extern void battle_texture_animation_effect_task(void);
extern BattleCommandFacechangeStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x0E "FACECHANGE" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_texture_animation_effect_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_facechange_start(BattleCommandFacechangeStartArg0 *arg0, BattleCommandFacechangeStartArg1 *arg1) {
    BattleCommandFacechangeStartArg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandFacechangeStartSnapshot snapshot;
        BattleCommandFacechangeStartNode *node;
        BattleCommandFacechangeStartPayload *payload;
        BattleCommandFacechangeStartChild_payload *child;

        if (unkC->unk8 != 0) {
            /* 0x4C-byte record for the id at params +0x8. */
            battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        }

        node = task_set_task(task_layer4, battle_texture_animation_effect_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;

        if (unkC->unk8 != 0) {
            payload->snapshot = snapshot;
        }

        arena_allocate_filled(&payload->unk4C, 0x124, 0);
        child = payload->unk4C;
        child->copy = *(BattleCommandFacechangeStartInner_copy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

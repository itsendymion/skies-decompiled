typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandMotionBindStartOwner;

typedef struct {
    char pad0[0xC];
    BattleCommandMotionBindStartOwner *unkC;
} BattleCommandMotionBindStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandMotionBindStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionBindStartInner *unk24;
} BattleCommandMotionBindStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandMotionBindStartGlobals;

typedef struct {
    char pad0[0x4C];
} BattleCommandMotionBindStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandMotionBindStartArg1 *unk4;
    char pad8[0x2C];
    void *unk34;
} BattleCommandMotionBindStartInner_payload;

typedef struct {
    BattleCommandMotionBindStartCopy copy;
    BattleCommandMotionBindStartInner_payload *unk4C;
} BattleCommandMotionBindStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionBindStartPayload *unk24;
} BattleCommandMotionBindStartNode;

extern void *task_layer4;
extern BattleCommandMotionBindStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandMotionBindStartCopy *arg1);
extern void battle_effect_hold_source_actor_task(void);
extern BattleCommandMotionBindStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x3F "MOTION BIND" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_effect_hold_source_actor_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_motion_bind_start(BattleCommandMotionBindStartArg0 *arg0, BattleCommandMotionBindStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandMotionBindStartOwner *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandMotionBindStartCopy copy;
        BattleCommandMotionBindStartNode *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_effect_hold_source_actor_task);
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
        {
            BattleCommandMotionBindStartPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x3C, 0);
            {
                BattleCommandMotionBindStartInner_payload *inner = payload->unk4C;
                inner->unk34 = unkC;
                inner->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

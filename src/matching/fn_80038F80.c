typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandMotionBindPlusStartResource;

typedef struct {
    char pad0[0xC];
    BattleCommandMotionBindPlusStartResource *unkC;
} BattleCommandMotionBindPlusStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandMotionBindPlusStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionBindPlusStartInner *unk24;
} BattleCommandMotionBindPlusStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandMotionBindPlusStartGlobals;

typedef struct {
    unsigned int words[0x13];
} BattleCommandMotionBindPlusStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandMotionBindPlusStartArg1 *unk4;
    char pad8[0x2C];
    BattleCommandMotionBindPlusStartResource *unk34;
} BattleCommandMotionBindPlusStartChild;

typedef struct {
    BattleCommandMotionBindPlusStartCopy copy;
    BattleCommandMotionBindPlusStartChild *unk4C;
} BattleCommandMotionBindPlusStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionBindPlusStartPayload *unk24;
} BattleCommandMotionBindPlusStartNode;

extern void *task_layer4;
extern BattleCommandMotionBindPlusStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandMotionBindPlusStartResource *arg0, void *arg1);
extern void battle_model_reference_load_by_id(void *arg0, BattleCommandMotionBindPlusStartCopy *arg1);
extern void battle_effect_hold_member_task(void);
extern BattleCommandMotionBindPlusStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x45 "MOTION BIND+" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_effect_hold_member_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_motion_bind_plus_start(BattleCommandMotionBindPlusStartArg0 *arg0, BattleCommandMotionBindPlusStartArg1 *arg1) {
    BattleCommandMotionBindPlusStartResource *resource = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(resource, unk4C) != 0) {
        BattleCommandMotionBindPlusStartCopy copy;
        BattleCommandMotionBindPlusStartNode *node;

        /* 0x4C-byte record for the id at params +0x8. */
        battle_model_reference_load_by_id(resource->unk8, &copy);
        node = task_set_task(task_layer4, battle_effect_hold_member_task);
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
            BattleCommandMotionBindPlusStartPayload *payload = node->unk24;
            BattleCommandMotionBindPlusStartChild *child;

            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x3C, 0);
            child = payload->unk4C;
            child->unk34 = resource;
            child->unk4 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    int unk8;
} BattleCommandScreenBullerStartOwner;

typedef struct {
    char pad0[0xC];
    BattleCommandScreenBullerStartOwner *unkC;
} BattleCommandScreenBullerStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandScreenBullerStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandScreenBullerStartInner *unk24;
} BattleCommandScreenBullerStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandScreenBullerStartGlobals;

typedef struct {
    char pad0[0x4C];
} BattleCommandScreenBullerStartCopy;

typedef struct {
    BattleCommandScreenBullerStartCopy copy;
    char pad4C[0x8];
    BattleCommandScreenBullerStartArg1 *unk54;
    char pad58[0x5C];
    BattleCommandScreenBullerStartOwner *unkB4;
} BattleCommandScreenBullerStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandScreenBullerStartPayload *unk24;
} BattleCommandScreenBullerStartNode;

extern void *task_layer4;
extern BattleCommandScreenBullerStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(int arg0, BattleCommandScreenBullerStartCopy *arg1);
extern void battle_command_screen_buller_task(void);
extern BattleCommandScreenBullerStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x42 "SCREEN BULLER" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_command_screen_buller_task task with a 0xB8-byte payload and returns 1; else 0.
 */
int battle_command_screen_buller_start(BattleCommandScreenBullerStartArg0 *arg0, BattleCommandScreenBullerStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandScreenBullerStartOwner *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandScreenBullerStartCopy copy;
        BattleCommandScreenBullerStartNode *node;

        if (unkC->unk8 != 0) {
            /* 0x4C-byte record for the id at params +0x8. */
            battle_model_reference_load_by_id(unkC->unk8, &copy);
        }

        node = task_set_task(task_layer4, battle_command_screen_buller_task);
        /* debug_print_compiled_out is an empty diagnostic stub: failures fall through. */
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Live command-task count; task callbacks decrement it on exit. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0xB8, 0);
        {
            BattleCommandScreenBullerStartPayload *payload = node->unk24;
            if (unkC->unk8 != 0) {
                payload->copy = copy;
            } else {
                *(u32 *)&payload->copy = 0;
            }
            payload->unkB4 = unkC;
            payload->unk54 = arg1;
        }
    } else {
        return 0;
    }

    return 1;
}

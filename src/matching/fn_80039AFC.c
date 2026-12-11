typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    void *unk8;
} BattleCommandTexscreenexStartOwner;

typedef struct {
    char pad0[0xC];
    BattleCommandTexscreenexStartOwner *unkC;
} BattleCommandTexscreenexStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandTexscreenexStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandTexscreenexStartInner *unk24;
} BattleCommandTexscreenexStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandTexscreenexStartGlobals;

typedef struct {
    char pad0[0x4C];
} BattleCommandTexscreenexStartCopy;

typedef struct {
    char pad0[0x4];
    BattleCommandTexscreenexStartArg1 *unk4;
    char pad8[0xC];
    void *unk14;
} BattleCommandTexscreenexStartInner_payload;

typedef struct {
    BattleCommandTexscreenexStartCopy copy;
    BattleCommandTexscreenexStartInner_payload *unk4C;
} BattleCommandTexscreenexStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandTexscreenexStartPayload *unk24;
} BattleCommandTexscreenexStartNode;

extern void *task_layer4;
extern BattleCommandTexscreenexStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandTexscreenexStartCopy *arg1);
extern void *memset(void *ptr, int value, unsigned long size);
extern void battle_scrolling_overlay_task(void);
extern BattleCommandTexscreenexStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Group-3 command 0x39 "TEXSCREENEX" (effect_commands_group3 +0x28 handler, dispatched by
 * battle_match_dispatch_group3_handler): when the params (entry +0xC) apply to the context actor,
 * starts a battle_scrolling_overlay_task task with a 0x58-byte payload and returns 1; else 0.
 */
int battle_command_texscreenex_start(BattleCommandTexscreenexStartArg0 *arg0, BattleCommandTexscreenexStartArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandTexscreenexStartOwner *unkC = arg0->unkC;

    /* Target applicability of params vs actor (context +0x24 -> +0x4C). */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandTexscreenexStartCopy copy;
        BattleCommandTexscreenexStartNode *node;

        if ((int)unkC->unk8 != 0) {
            /* 0x4C-byte record for the id at params +0x8. */
            battle_model_reference_load_by_id(unkC->unk8, &copy);
        } else {
            memset(&copy, 0, sizeof(copy));
        }

        node = task_set_task(task_layer4, battle_scrolling_overlay_task);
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
            BattleCommandTexscreenexStartPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x18, 0);
            {
                BattleCommandTexscreenexStartInner_payload *inner = payload->unk4C;
                inner->unk14 = unkC;
                inner->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

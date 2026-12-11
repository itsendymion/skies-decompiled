typedef unsigned int u32;

typedef struct {
    char bytes[0x174];
} BattleCommandHitWeaponStartInner_copy;

typedef struct {
    BattleCommandHitWeaponStartInner_copy copy;
} BattleCommandHitWeaponStartArg0_inner;

typedef struct {
    char pad0[0xC];
    BattleCommandHitWeaponStartArg0_inner *unkC;
} BattleCommandHitWeaponStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandHitWeaponStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandHitWeaponStartInner *unk24;
} BattleCommandHitWeaponStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandHitWeaponStartGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandHitWeaponStartSnapshot;

typedef struct {
    char pad0[0x8];
    BattleCommandHitWeaponStartArg1 *unk8;
    char padC[0x20];
    BattleCommandHitWeaponStartInner_copy copy;
} BattleCommandHitWeaponStartChild_payload;

typedef struct {
    BattleCommandHitWeaponStartSnapshot snapshot;
    BattleCommandHitWeaponStartChild_payload *unk4C;
} BattleCommandHitWeaponStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandHitWeaponStartPayload *unk24;
} BattleCommandHitWeaponStartNode;

extern void *task_layer4;
extern BattleCommandHitWeaponStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(BattleCommandHitWeaponStartArg0_inner *arg0, void *arg1);
extern void battle_character_attachment_object(BattleCommandHitWeaponStartArg1 *arg0, int arg1, BattleCommandHitWeaponStartSnapshot **arg2);
extern void battle_orbiting_effect_task(void);
extern BattleCommandHitWeaponStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

/*
 * Script command "HIT WEAPON" (effect_commands_group3 entry 14, id 0x0D, +0x28 handler): when
 * battle_command_params_apply_to_actor accepts the command resource for the context, spawn a
 * battle_orbiting_effect_task task (attached effect) with a zeroed payload.
 * Returns 1 on spawn, 0 on rejection.
 */
int battle_command_hit_weapon_start(BattleCommandHitWeaponStartArg0 *arg0, BattleCommandHitWeaponStartArg1 *arg1) {
    BattleCommandHitWeaponStartArg0_inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    /* Only spawn when the resource applies to the context state record. */
    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandHitWeaponStartSnapshot *snapshot;
        BattleCommandHitWeaponStartNode *node;
        BattleCommandHitWeaponStartPayload *payload;
        BattleCommandHitWeaponStartChild_payload *child;

        /* Return value ignored: snapshot stays uninitialised if entry 1 is missing. */
        battle_character_attachment_object(arg1, 1, &snapshot);
        node = task_set_task(task_layer4, battle_orbiting_effect_task);
        if (node == 0) {
            /* "Error: tasSetTask" -- logged only; execution continues. */
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            /* "Error: tasSetTask align" (task not 32-byte aligned). */
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        /* Pending-task count; the task decrements it when it finishes. */
        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;
        payload->snapshot = *snapshot;
        arena_allocate_filled(&payload->unk4C, 0x1A0, 0);
        child = payload->unk4C;
        /* First 0x174 bytes of the resource. */
        child->copy = unkC->copy;
        child->unk8 = arg1;
    } else {
        return 0;
    }

    return 1;
}

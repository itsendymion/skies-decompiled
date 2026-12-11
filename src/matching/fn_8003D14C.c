typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x4];
    u32 flags;
    char pad14[0x31];
    u8 unk45;
    char pad46[0xA];
} BattleCommandStartTrailEffectOwner;

typedef struct {
    char pad0[0xC];
    BattleCommandStartTrailEffectOwner *unkC;
} BattleCommandStartTrailEffectArg0;

typedef struct {
    char pad0[0x4C];
    u8 *unk4C;
} BattleCommandStartTrailEffectInner;

typedef struct {
    char pad0[0x24];
    BattleCommandStartTrailEffectInner *unk24;
} BattleCommandStartTrailEffectArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandStartTrailEffectGlobals;

typedef struct {
    char bytes[0x4C];
} BattleCommandStartTrailEffectSnapshot;

typedef struct {
    char pad0[0x4];
    BattleCommandStartTrailEffectArg1 *unk4;
    char pad8[0x18];
    BattleCommandStartTrailEffectOwner copy;
} BattleCommandStartTrailEffectChild;

typedef struct {
    BattleCommandStartTrailEffectSnapshot snapshot;
    BattleCommandStartTrailEffectChild *unk4C;
} BattleCommandStartTrailEffectPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandStartTrailEffectPayload *unk24;
} BattleCommandStartTrailEffectNode;

extern void *task_layer4;
extern BattleCommandStartTrailEffectGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_active_byte_value_normalised(u8 arg0);
extern void battle_model_reference_load_by_id(int arg0, BattleCommandStartTrailEffectSnapshot *arg1);
extern void battle_trail_ribbon_task(void);
extern BattleCommandStartTrailEffectNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);
extern void *memset(void *dst, int value, unsigned int size);

int battle_command_start_trail_effect(BattleCommandStartTrailEffectArg0 *arg0, BattleCommandStartTrailEffectArg1 *arg1) {
    BattleCommandStartTrailEffectOwner *owner = arg0->unkC;
    u8 *resource = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(owner, resource) != 0) {
        BattleCommandStartTrailEffectSnapshot snapshot;
        BattleCommandStartTrailEffectNode *node;
        BattleCommandStartTrailEffectPayload *payload;
        BattleCommandStartTrailEffectChild *child;

        if ((owner->flags & 0x8000) != 0 && owner->unk45 != 0xFF &&
            owner->unk45 != (signed char)battle_active_byte_value_normalised(resource[0])) {
            return 0;
        }

        if (owner->unk8 != 0) {
            battle_model_reference_load_by_id(owner->unk8, &snapshot);
        } else {
            memset(&snapshot, 0, sizeof(snapshot));
        }

        node = task_set_task(task_layer4, battle_trail_ribbon_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        payload = node->unk24;
        payload->snapshot = snapshot;
        arena_allocate_filled(&payload->unk4C, 0x70, 0);
        child = payload->unk4C;
        child->copy = *owner;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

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
} fn_8003D14C_owner;

typedef struct {
    char pad0[0xC];
    fn_8003D14C_owner *unkC;
} fn_8003D14C_arg0;

typedef struct {
    char pad0[0x4C];
    u8 *unk4C;
} fn_8003D14C_inner;

typedef struct {
    char pad0[0x24];
    fn_8003D14C_inner *unk24;
} fn_8003D14C_arg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} fn_8003D14C_globals;

typedef struct {
    char bytes[0x4C];
} fn_8003D14C_snapshot;

typedef struct {
    char pad0[0x4];
    fn_8003D14C_arg1 *unk4;
    char pad8[0x18];
    fn_8003D14C_owner copy;
} fn_8003D14C_child;

typedef struct {
    fn_8003D14C_snapshot snapshot;
    fn_8003D14C_child *unk4C;
} fn_8003D14C_payload;

typedef struct {
    char pad0[0x24];
    fn_8003D14C_payload *unk24;
} fn_8003D14C_node;

extern void *task_layer4;
extern fn_8003D14C_globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_active_byte_value_normalised(u8 arg0);
extern void battle_model_reference_load_by_id(int arg0, fn_8003D14C_snapshot *arg1);
extern void battle_trail_ribbon_task(void);
extern fn_8003D14C_node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);
extern void *memset(void *dst, int value, unsigned int size);

int battle_command_start_trail_effect(fn_8003D14C_arg0 *arg0, fn_8003D14C_arg1 *arg1) {
    fn_8003D14C_owner *owner = arg0->unkC;
    u8 *resource = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(owner, resource) != 0) {
        fn_8003D14C_snapshot snapshot;
        fn_8003D14C_node *node;
        fn_8003D14C_payload *payload;
        fn_8003D14C_child *child;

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

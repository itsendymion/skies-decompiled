typedef unsigned int u32;

typedef struct { char bytes[0x7C]; } Fn8003ABCCInnerCopy;
typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x84];
} Fn8003ABCCArg0Inner;
typedef struct { char pad0[0xC]; Fn8003ABCCArg0Inner *unkC; } Fn8003ABCCArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003ABCCInner;
typedef struct { char pad0[0x24]; Fn8003ABCCInner *unk24; } Fn8003ABCCArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003ABCCGlobals;
typedef struct { char bytes[0x4C]; } Fn8003ABCCSnapshot;
typedef struct {
    char pad0[0x8];
    Fn8003ABCCArg1 *unk8;
    char padC[0x4];
    Fn8003ABCCInnerCopy copy;
} Fn8003ABCCChildPayload;
typedef struct {
    Fn8003ABCCSnapshot snapshot;
    Fn8003ABCCChildPayload *unk4C;
} Fn8003ABCCPayload;
typedef struct { char pad0[0x24]; Fn8003ABCCPayload *unk24; } Fn8003ABCCNode;

extern void *task_layer4;
extern Fn8003ABCCGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003ABCCArg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, Fn8003ABCCSnapshot *arg1);
extern void battle_projectile_spawner_task(void);
extern Fn8003ABCCNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_target_model_start(Fn8003ABCCArg0 *arg0, Fn8003ABCCArg1 *arg1) {
    Fn8003ABCCArg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003ABCCSnapshot snapshot;
        Fn8003ABCCNode *node;
        Fn8003ABCCPayload *payload;
        Fn8003ABCCChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_projectile_spawner_task);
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
        arena_allocate_filled(&payload->unk4C, 0x8C, 0);
        child = payload->unk4C;
        child->copy = *(Fn8003ABCCInnerCopy *)unkC;
        child->unk8 = arg1;
    } else {
        return 0;
    }

    return 1;
}

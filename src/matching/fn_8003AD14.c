typedef unsigned int u32;

typedef struct { char bytes[0x90]; } Fn8003AD14InnerCopy;
typedef struct { char pad0[0x8]; int unk8; char padC[0x84]; } Fn8003AD14Arg0Inner;
typedef struct { char pad0[0xC]; Fn8003AD14Arg0Inner *unkC; } Fn8003AD14Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003AD14Inner;
typedef struct { char pad0[0x24]; Fn8003AD14Inner *unk24; } Fn8003AD14Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003AD14Globals;
typedef struct { char bytes[0x4C]; } Fn8003AD14Snapshot;
typedef struct {
    char pad0[0x4];
    Fn8003AD14Arg1 *unk4;
    char pad8[0x14];
    Fn8003AD14InnerCopy copy;
} Fn8003AD14ChildPayload;
typedef struct {
    Fn8003AD14Snapshot snapshot;
    Fn8003AD14ChildPayload *unk4C;
} Fn8003AD14Payload;
typedef struct { char pad0[0x24]; Fn8003AD14Payload *unk24; } Fn8003AD14Node;

extern void *task_layer4;
extern Fn8003AD14Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003AD14Arg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, Fn8003AD14Snapshot *arg1);
extern void battle_model_projectile_task(void);
extern Fn8003AD14Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_fade_model_start(Fn8003AD14Arg0 *arg0, Fn8003AD14Arg1 *arg1) {
    Fn8003AD14Arg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003AD14Snapshot snapshot;
        Fn8003AD14Node *node;
        Fn8003AD14Payload *payload;
        Fn8003AD14ChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_model_projectile_task);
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
        arena_allocate_filled(&payload->unk4C, 0xAC, 0);
        child = payload->unk4C;
        child->copy = *(Fn8003AD14InnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

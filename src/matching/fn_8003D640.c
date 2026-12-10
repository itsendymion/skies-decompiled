typedef unsigned int u32;

typedef struct { char bytes[0x1A8]; } Fn8003D640InnerCopy;
typedef struct {
    char pad0[0x8];
    int unk8;
    char padC[0x19C];
} Fn8003D640Arg0Inner;
typedef struct { char pad0[0xC]; Fn8003D640Arg0Inner *unkC; } Fn8003D640Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003D640Inner;
typedef struct { char pad0[0x24]; Fn8003D640Inner *unk24; } Fn8003D640Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003D640Globals;
typedef struct { char bytes[0x4C]; } Fn8003D640Snapshot;
typedef struct {
    char pad0[0x4];
    Fn8003D640Arg1 *unk4;
    char pad8[0x14];
    Fn8003D640InnerCopy copy;
} Fn8003D640ChildPayload;
typedef struct {
    Fn8003D640Snapshot snapshot;
    Fn8003D640ChildPayload *unk4C;
} Fn8003D640Payload;
typedef struct { char pad0[0x24]; Fn8003D640Payload *unk24; } Fn8003D640Node;

extern void *task_layer4;
extern Fn8003D640Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003D640Arg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, Fn8003D640Snapshot *arg1);
extern void battle_command_effect_model_task(void);
extern Fn8003D640Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_start_effect_task(Fn8003D640Arg0 *arg0, Fn8003D640Arg1 *arg1) {
    Fn8003D640Arg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003D640Snapshot snapshot;
        Fn8003D640Node *node;
        Fn8003D640Payload *payload;
        Fn8003D640ChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_command_effect_model_task);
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
        arena_allocate_filled(&payload->unk4C, 0x1C4, 0);
        child = payload->unk4C;
        child->copy = *(Fn8003D640InnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

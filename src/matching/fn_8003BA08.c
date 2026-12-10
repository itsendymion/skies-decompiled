typedef unsigned int u32;

typedef struct { char bytes[0x164]; } Fn8003BA08InnerCopy;
typedef struct { char pad0[0x8]; int unk8; char padC[0x84]; } Fn8003BA08Arg0Inner;
typedef struct { char pad0[0xC]; Fn8003BA08Arg0Inner *unkC; } Fn8003BA08Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003BA08Inner;
typedef struct { char pad0[0x24]; Fn8003BA08Inner *unk24; } Fn8003BA08Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003BA08Globals;
typedef struct { char bytes[0x4C]; } Fn8003BA08Snapshot;
typedef struct {
    char pad0[0x4];
    Fn8003BA08Arg1 *unk4;
    char pad8[0x20];
    Fn8003BA08InnerCopy copy;
} Fn8003BA08ChildPayload;
typedef struct {
    Fn8003BA08Snapshot snapshot;
    Fn8003BA08ChildPayload *unk4C;
} Fn8003BA08Payload;
typedef struct { char pad0[0x24]; Fn8003BA08Payload *unk24; } Fn8003BA08Node;

extern void *task_layer4;
extern Fn8003BA08Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(Fn8003BA08Arg0Inner *arg0, void *arg1);
extern void battle_model_reference_load_by_id(int arg0, Fn8003BA08Snapshot *arg1);
extern void battle_particle_burst_emitter_task(void);
extern Fn8003BA08Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_sparc_model_start(Fn8003BA08Arg0 *arg0, Fn8003BA08Arg1 *arg1) {
    Fn8003BA08Arg0Inner *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003BA08Snapshot snapshot;
        Fn8003BA08Node *node;
        Fn8003BA08Payload *payload;
        Fn8003BA08ChildPayload *child;

        battle_model_reference_load_by_id(unkC->unk8, &snapshot);
        node = task_set_task(task_layer4, battle_particle_burst_emitter_task);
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
        arena_allocate_filled(&payload->unk4C, 0x18C, 0);
        child = payload->unk4C;
        child->copy = *(Fn8003BA08InnerCopy *)unkC;
        child->unk4 = arg1;
    } else {
        return 0;
    }

    return 1;
}

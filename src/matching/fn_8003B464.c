typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } Fn8003B464Owner;
typedef struct { char pad0[0xC]; Fn8003B464Owner *unkC; } Fn8003B464Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003B464Inner;
typedef struct { char pad0[0x24]; Fn8003B464Inner *unk24; } Fn8003B464Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003B464Globals;
typedef struct { char pad0[0x4C]; } Fn8003B464Copy;
typedef struct {
    char pad0[0x4];
    Fn8003B464Arg1 *unk4;
    char pad8[0x84];
    Fn8003B464Owner *unk8C;
} Fn8003B464Child;
typedef struct {
    Fn8003B464Copy copy;
    Fn8003B464Child *unk4C;
} Fn8003B464Payload;
typedef struct { char pad0[0x24]; Fn8003B464Payload *unk24; } Fn8003B464Node;

extern void *task_layer4;
extern Fn8003B464Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, Fn8003B464Copy *arg1);
extern void battle_particle_group_spawn_two_level(void);
extern Fn8003B464Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_upsmoke_ex_start(Fn8003B464Arg0 *arg0, Fn8003B464Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    Fn8003B464Owner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003B464Copy copy;
        Fn8003B464Node *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_particle_group_spawn_two_level);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            Fn8003B464Payload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x90, 0);
            {
                Fn8003B464Child *child = payload->unk4C;
                child->unk8C = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

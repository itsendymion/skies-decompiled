typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } Fn8003BC58Owner;
typedef struct { char pad0[0xC]; Fn8003BC58Owner *unkC; } Fn8003BC58Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003BC58Inner;
typedef struct { char pad0[0x24]; Fn8003BC58Inner *unk24; } Fn8003BC58Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003BC58Globals;
typedef struct { char pad0[0x4C]; } Fn8003BC58Copy;
typedef struct {
    Fn8003BC58Arg1 *unk0;
    Fn8003BC58Owner *unk4;
} Fn8003BC58Child;
typedef struct {
    Fn8003BC58Copy copy;
    Fn8003BC58Child *unk4C;
} Fn8003BC58Payload;
typedef struct { char pad0[0x24]; Fn8003BC58Payload *unk24; } Fn8003BC58Node;

extern void *task_layer4;
extern Fn8003BC58Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, Fn8003BC58Copy *arg1);
extern void battle_effect_copy_texture_to_character(void);
extern Fn8003BC58Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_texchange_start(Fn8003BC58Arg0 *arg0, Fn8003BC58Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    Fn8003BC58Owner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003BC58Copy copy;
        Fn8003BC58Node *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_effect_copy_texture_to_character);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            Fn8003BC58Payload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x8, 0);
            {
                Fn8003BC58Child *child = payload->unk4C;
                child->unk4 = unkC;
                child->unk0 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

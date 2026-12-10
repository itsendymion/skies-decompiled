typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } Fn8003D520Owner;
typedef struct { char pad0[0xC]; Fn8003D520Owner *unkC; } Fn8003D520Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003D520Inner;
typedef struct { char pad0[0x24]; Fn8003D520Inner *unk24; } Fn8003D520Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003D520Globals;
typedef struct { char pad0[0x4C]; } Fn8003D520Copy;
typedef struct {
    char pad0[0x70];
    Fn8003D520Arg1 *unk70;
    char pad74[0x4C];
    void *unkC0;
} Fn8003D520InnerPayload;
typedef struct {
    Fn8003D520Copy copy;
    Fn8003D520InnerPayload *unk4C;
} Fn8003D520Payload;
typedef struct { char pad0[0x24]; Fn8003D520Payload *unk24; } Fn8003D520Node;

extern void *task_layer4;
extern Fn8003D520Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, Fn8003D520Copy *arg1);
extern void battle_camera_path_effect_task(void);
extern Fn8003D520Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_start_camera_path_effect(Fn8003D520Arg0 *arg0, Fn8003D520Arg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    Fn8003D520Owner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003D520Copy copy;
        Fn8003D520Node *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_camera_path_effect_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            Fn8003D520Payload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0xC4, 0);
            {
                Fn8003D520InnerPayload *inner = payload->unk4C;
                inner->unkC0 = unkC;
                inner->unk70 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

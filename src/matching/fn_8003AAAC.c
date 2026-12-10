typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } Fn8003AAACOwner;
typedef struct { char pad0[0xC]; Fn8003AAACOwner *unkC; } Fn8003AAACArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003AAACInner;
typedef struct { char pad0[0x24]; Fn8003AAACInner *unk24; } Fn8003AAACArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003AAACGlobals;
typedef struct { char pad0[0x4C]; } Fn8003AAACCopy;
typedef struct {
    char pad0[0x4];
    Fn8003AAACArg1 *unk4;
    char pad8[0x34];
    Fn8003AAACOwner *unk3C;
} Fn8003AAACChild;
typedef struct {
    Fn8003AAACCopy copy;
    Fn8003AAACChild *unk4C;
} Fn8003AAACPayload;
typedef struct { char pad0[0x24]; Fn8003AAACPayload *unk24; } Fn8003AAACNode;

extern void *task_layer4;
extern Fn8003AAACGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, Fn8003AAACCopy *arg1);
extern void battle_beam_effect_task(void);
extern Fn8003AAACNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_thunder_start(Fn8003AAACArg0 *arg0, Fn8003AAACArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    Fn8003AAACOwner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        Fn8003AAACCopy copy;
        Fn8003AAACNode *node;

        battle_model_reference_load_by_id(unkC->unk8, &copy);
        node = task_set_task(task_layer4, battle_beam_effect_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x58, 0);
        {
            Fn8003AAACPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0x40, 0);
            {
                Fn8003AAACChild *child = payload->unk4C;
                child->unk3C = unkC;
                child->unk4 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

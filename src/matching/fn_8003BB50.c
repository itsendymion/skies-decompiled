typedef unsigned int u32;

typedef struct {
    char pad0[0x14];
    short start;
    short end;
    char pad18[0x36];
    short divisor;
} Fn8003BB50Resource;
typedef struct { char pad0[0xC]; Fn8003BB50Resource *unkC; } Fn8003BB50Arg0;
typedef struct { char pad0[0x4C]; void *unk4C; } Fn8003BB50Inner;
typedef struct { char pad0[0x24]; Fn8003BB50Inner *unk24; } Fn8003BB50Arg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } Fn8003BB50Globals;
typedef struct {
    char pad0[0x4];
    Fn8003BB50Arg1 *unk4;
    char pad8[0x8];
    short index;
    short next;
    char pad14[0x4C];
    Fn8003BB50Resource *resource;
} Fn8003BB50Payload;
typedef struct { char pad0[0x24]; Fn8003BB50Payload *unk24; } Fn8003BB50Node;

extern void *task_layer4;
extern Fn8003BB50Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_character_colour_flash_task(void);
extern Fn8003BB50Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_putcopymodel_start(Fn8003BB50Arg0 *arg0, Fn8003BB50Arg1 *arg1) {
    short index;
    void *unk4C = arg1->unk24->unk4C;
    Fn8003BB50Resource *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        for (index = unkC->start; index < unkC->end; index++) {
            if ((index % unkC->divisor) == 0) {
                Fn8003BB50Node *node = task_set_task(task_layer4, battle_character_colour_flash_task);
                Fn8003BB50Payload *payload;

                if (node == 0) {
                    debug_print_compiled_out(battle_task_null_message);
                }
                if (((u32)node & 0x1F) != 0) {
                    debug_print_compiled_out(battle_task_misaligned_message);
                }
                battle_state.unk1C4++;
                arena_allocate_filled(&node->unk24, 0x64, 0);
                payload = node->unk24;
                payload->resource = unkC;
                payload->unk4 = arg1;
                payload->index = index;
                payload->next = payload->index + 1;
            }
        }
    } else {
        return 0;
    }
    return 1;
}

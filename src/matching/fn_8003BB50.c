typedef unsigned int u32;

typedef struct {
    char pad0[0x14];
    short start;
    short end;
    char pad18[0x36];
    short divisor;
} BattleCommandPutcopymodelStartResource;
typedef struct { char pad0[0xC]; BattleCommandPutcopymodelStartResource *unkC; } BattleCommandPutcopymodelStartArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandPutcopymodelStartInner;
typedef struct { char pad0[0x24]; BattleCommandPutcopymodelStartInner *unk24; } BattleCommandPutcopymodelStartArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandPutcopymodelStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandPutcopymodelStartArg1 *unk4;
    char pad8[0x8];
    short index;
    short next;
    char pad14[0x4C];
    BattleCommandPutcopymodelStartResource *resource;
} BattleCommandPutcopymodelStartPayload;
typedef struct { char pad0[0x24]; BattleCommandPutcopymodelStartPayload *unk24; } BattleCommandPutcopymodelStartNode;

extern void *task_layer4;
extern BattleCommandPutcopymodelStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_character_colour_flash_task(void);
extern BattleCommandPutcopymodelStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_putcopymodel_start(BattleCommandPutcopymodelStartArg0 *arg0, BattleCommandPutcopymodelStartArg1 *arg1) {
    short index;
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandPutcopymodelStartResource *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        for (index = unkC->start; index < unkC->end; index++) {
            if ((index % unkC->divisor) == 0) {
                BattleCommandPutcopymodelStartNode *node = task_set_task(task_layer4, battle_character_colour_flash_task);
                BattleCommandPutcopymodelStartPayload *payload;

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

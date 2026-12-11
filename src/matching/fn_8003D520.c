typedef unsigned int u32;

typedef struct { char pad0[0x8]; void *unk8; } BattleCommandStartCameraPathEffectOwner;
typedef struct { char pad0[0xC]; BattleCommandStartCameraPathEffectOwner *unkC; } BattleCommandStartCameraPathEffectArg0;
typedef struct { char pad0[0x4C]; void *unk4C; } BattleCommandStartCameraPathEffectInner;
typedef struct { char pad0[0x24]; BattleCommandStartCameraPathEffectInner *unk24; } BattleCommandStartCameraPathEffectArg1;
typedef struct { char pad0[0x1C4]; int unk1C4; } BattleCommandStartCameraPathEffectGlobals;
typedef struct { char pad0[0x4C]; } BattleCommandStartCameraPathEffectCopy;
typedef struct {
    char pad0[0x70];
    BattleCommandStartCameraPathEffectArg1 *unk70;
    char pad74[0x4C];
    void *unkC0;
} BattleCommandStartCameraPathEffectInnerPayload;
typedef struct {
    BattleCommandStartCameraPathEffectCopy copy;
    BattleCommandStartCameraPathEffectInnerPayload *unk4C;
} BattleCommandStartCameraPathEffectPayload;
typedef struct { char pad0[0x24]; BattleCommandStartCameraPathEffectPayload *unk24; } BattleCommandStartCameraPathEffectNode;

extern void *task_layer4;
extern BattleCommandStartCameraPathEffectGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern int battle_model_reference_load_by_id(void *arg0, BattleCommandStartCameraPathEffectCopy *arg1);
extern void battle_camera_path_effect_task(void);
extern BattleCommandStartCameraPathEffectNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_start_camera_path_effect(BattleCommandStartCameraPathEffectArg0 *arg0, BattleCommandStartCameraPathEffectArg1 *arg1) {
    void *unk4C = arg1->unk24->unk4C;
    BattleCommandStartCameraPathEffectOwner *unkC = arg0->unkC;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandStartCameraPathEffectCopy copy;
        BattleCommandStartCameraPathEffectNode *node;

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
            BattleCommandStartCameraPathEffectPayload *payload = node->unk24;
            payload->copy = copy;
            arena_allocate_filled(&payload->unk4C, 0xC4, 0);
            {
                BattleCommandStartCameraPathEffectInnerPayload *inner = payload->unk4C;
                inner->unkC0 = unkC;
                inner->unk70 = arg1;
            }
        }
    } else {
        return 0;
    }

    return 1;
}

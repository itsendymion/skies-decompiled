typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandExtCharaStartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandExtCharaStartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandExtCharaStartTargetInner *inner24; } BattleCommandExtCharaStartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandExtCharaStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandExtCharaStartTarget *target4;
    char pad8[0x18];
    void *source20;
} BattleCommandExtCharaStartPayload;
typedef struct { char pad0[0x24]; BattleCommandExtCharaStartPayload *payload24; } BattleCommandExtCharaStartNode;

extern void *task_layer4;
extern BattleCommandExtCharaStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_ext_chara_task(void);
extern BattleCommandExtCharaStartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_ext_chara_start(BattleCommandExtCharaStartSource *source, BattleCommandExtCharaStartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandExtCharaStartNode *node = task_set_task(task_layer4, battle_command_ext_chara_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x24, 0);
        {
            BattleCommandExtCharaStartPayload *payload = node->payload24;
            payload->source20 = source_value;
            payload->target4 = target;
        }
    }
    return 1;
}

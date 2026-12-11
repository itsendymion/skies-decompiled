typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandAllFadeOutStartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandAllFadeOutStartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandAllFadeOutStartTargetInner *inner24; } BattleCommandAllFadeOutStartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandAllFadeOutStartGlobals;
typedef struct {
    BattleCommandAllFadeOutStartTarget *target0;
    char pad4[0x4];
    void *source8;
} BattleCommandAllFadeOutStartPayload;
typedef struct { char pad0[0x24]; BattleCommandAllFadeOutStartPayload *payload24; } BattleCommandAllFadeOutStartNode;

extern void *task_layer4;
extern BattleCommandAllFadeOutStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_all_fade_out_task(void);
extern BattleCommandAllFadeOutStartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_all_fade_out_start(BattleCommandAllFadeOutStartSource *source, BattleCommandAllFadeOutStartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandAllFadeOutStartNode *node = task_set_task(task_layer4, battle_command_all_fade_out_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xC, 0);
        {
            BattleCommandAllFadeOutStartPayload *payload = node->payload24;
            payload->source8 = source_value;
            payload->target0 = target;
        }
    }
    return 1;
}

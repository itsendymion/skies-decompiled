typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandPointLightStartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandPointLightStartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandPointLightStartTargetInner *inner24; } BattleCommandPointLightStartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandPointLightStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandPointLightStartTarget *target4;
    char pad8[0xA0];
    void *sourceA8;
} BattleCommandPointLightStartPayload;
typedef struct { char pad0[0x24]; BattleCommandPointLightStartPayload *payload24; } BattleCommandPointLightStartNode;

extern void *task_layer4;
extern BattleCommandPointLightStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_point_light_task(void);
extern BattleCommandPointLightStartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_point_light_start(BattleCommandPointLightStartSource *source, BattleCommandPointLightStartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandPointLightStartNode *node = task_set_task(task_layer4, battle_command_point_light_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xAC, 0);
        {
            BattleCommandPointLightStartPayload *payload = node->payload24;
            payload->sourceA8 = source_value;
            payload->target4 = target;
        }
    } else {
        return 0;
    }
    return 1;
}

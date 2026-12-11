typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandCharaPressStartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandCharaPressStartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandCharaPressStartTargetInner *inner24; } BattleCommandCharaPressStartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandCharaPressStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandCharaPressStartTarget *target4;
    char pad8[0x40];
    void *source48;
} BattleCommandCharaPressStartPayload;
typedef struct { char pad0[0x24]; BattleCommandCharaPressStartPayload *payload24; } BattleCommandCharaPressStartNode;

extern void *task_layer4;
extern BattleCommandCharaPressStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_chara_press_task(void);
extern BattleCommandCharaPressStartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_chara_press_start(BattleCommandCharaPressStartSource *source, BattleCommandCharaPressStartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandCharaPressStartNode *node = task_set_task(task_layer4, battle_command_chara_press_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x4C, 0);
        {
            BattleCommandCharaPressStartPayload *payload = node->payload24;
            payload->source48 = source_value;
            payload->target4 = target;
        }
    } else {
        return 0;
    }
    return 1;
}

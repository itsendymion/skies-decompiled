typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandPauseRangeStartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandPauseRangeStartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandPauseRangeStartTargetInner *inner24; } BattleCommandPauseRangeStartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandPauseRangeStartGlobals;
typedef struct {
    char pad0[0x4];
    BattleCommandPauseRangeStartTarget *target4;
    char pad8[0x8];
    void *source10;
    char pad14[0x24];
} BattleCommandPauseRangeStartPayload;
typedef struct { char pad0[0x24]; BattleCommandPauseRangeStartPayload *payload24; } BattleCommandPauseRangeStartNode;

extern void *task_layer4;
extern BattleCommandPauseRangeStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_pause_range_task(void);
extern BattleCommandPauseRangeStartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_pause_range_start(BattleCommandPauseRangeStartSource *source, BattleCommandPauseRangeStartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandPauseRangeStartNode *node = task_set_task(task_layer4, battle_command_pause_range_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x38, 0);
        {
            BattleCommandPauseRangeStartPayload *payload = node->payload24;
            payload->source10 = source_value;
            payload->target4 = target;
        }
    } else {
        return 0;
    }
    return 1;
}

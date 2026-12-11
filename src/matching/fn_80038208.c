typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } BattleCommandSysCamera2StartSource;
typedef struct { char pad0[0x4C]; void *value4C; } BattleCommandSysCamera2StartTargetInner;
typedef struct { char pad0[0x24]; BattleCommandSysCamera2StartTargetInner *inner24; } BattleCommandSysCamera2StartTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } BattleCommandSysCamera2StartGlobals;
typedef struct {
    char pad0[0x78];
    BattleCommandSysCamera2StartTarget *target78;
    char pad7C[0x38];
    void *sourceB4;
} BattleCommandSysCamera2StartPayload;
typedef struct { char pad0[0x24]; BattleCommandSysCamera2StartPayload *payload24; } BattleCommandSysCamera2StartNode;

extern void *task_layer4;
extern BattleCommandSysCamera2StartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_sys_camera2_task(void);
extern BattleCommandSysCamera2StartNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_sys_camera2_start(BattleCommandSysCamera2StartSource *source, BattleCommandSysCamera2StartTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        BattleCommandSysCamera2StartNode *node = task_set_task(task_layer4, battle_command_sys_camera2_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xB8, 0);
        {
            BattleCommandSysCamera2StartPayload *payload = node->payload24;
            payload->sourceB4 = source_value;
            payload->target78 = target;
        }
    }
    return 1;
}

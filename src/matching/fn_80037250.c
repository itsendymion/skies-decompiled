typedef struct BattleCommandSampleStartResource {
    char pad_00[0x0C];
    void *value_0C;
} BattleCommandSampleStartResource;

typedef struct BattleCommandSampleStartInner {
    char pad_00[0x4C];
    void *value_4C;
} BattleCommandSampleStartInner;

typedef struct BattleCommandSampleStartContext {
    char pad_00[0x24];
    BattleCommandSampleStartInner *inner_24;
} BattleCommandSampleStartContext;

typedef struct BattleCommandSampleStartPayload {
    char pad_00[0x74];
    BattleCommandSampleStartContext *context_74;
    char pad_78[0x100];
    void *resource_178;
} BattleCommandSampleStartPayload;

typedef struct BattleCommandSampleStartNode {
    char pad_00[0x24];
    BattleCommandSampleStartPayload *payload_24;
} BattleCommandSampleStartNode;

extern void battle_command_system_camera_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern BattleCommandSampleStartNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_sample_start(BattleCommandSampleStartResource *resource,
                 BattleCommandSampleStartContext *context)
{
    void *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        BattleCommandSampleStartNode *node = battle_task_node_create_counted(battle_command_system_camera_task);
        BattleCommandSampleStartPayload *payload;

        arena_allocate_filled(&node->payload_24, 0x17C, 0);
        payload = node->payload_24;
        payload->resource_178 = resource_value;
        payload->context_74 = context;
    } else {
        return 0;
    }

    return 1;
}

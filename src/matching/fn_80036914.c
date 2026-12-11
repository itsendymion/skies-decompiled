typedef struct BattleCommandFpFadeFpStartResource {
    char pad_00[0x0C];
    void *value_0C;
} BattleCommandFpFadeFpStartResource;

typedef struct BattleCommandFpFadeFpStartInner {
    char pad_00[0x4C];
    void *value_4C;
} BattleCommandFpFadeFpStartInner;

typedef struct BattleCommandFpFadeFpStartContext {
    char pad_00[0x24];
    BattleCommandFpFadeFpStartInner *inner_24;
} BattleCommandFpFadeFpStartContext;

typedef struct BattleCommandFpFadeFpStartPayload {
    BattleCommandFpFadeFpStartContext *context_00;
    void *resource_04;
    char pad_08[8];
} BattleCommandFpFadeFpStartPayload;

typedef struct BattleCommandFpFadeFpStartNode {
    char pad_00[0x24];
    BattleCommandFpFadeFpStartPayload *payload_24;
} BattleCommandFpFadeFpStartNode;

extern void battle_command_fp_fade_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern BattleCommandFpFadeFpStartNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_fp_fade_fp_start(BattleCommandFpFadeFpStartResource *resource,
                 BattleCommandFpFadeFpStartContext *context)
{
    void *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        BattleCommandFpFadeFpStartNode *node = battle_task_node_create_counted(battle_command_fp_fade_task);
        BattleCommandFpFadeFpStartPayload *payload;

        arena_allocate_filled(&node->payload_24, 0x10, 0);
        payload = node->payload_24;
        payload->context_00 = context;
        payload->resource_04 = resource_value;
    } else {
        return 0;
    }

    return 1;
}

/* Queues a compatible resource as a callback payload. */
typedef signed short s16;

typedef struct Resource {
    char pad_00[0x0C];
    void *value_0C;
} Resource;

typedef struct ResourceValue {
    s16 value_00;
    char pad_02[0x2E];
    float value_30;
    float value_34;
    float value_38;
} ResourceValue;

typedef struct ContextInner {
    char pad_00[0x4C];
    void *value_4C;
} ContextInner;

typedef struct Context {
    char pad_00[0x24];
    ContextInner *inner_24;
} Context;

typedef struct Payload {
    Context *context_00;
    char pad_04[0x38];
    float value_3C;
    float value_40;
    float value_44;
    char pad_48[0x38];
    s16 value_80;
    char pad_82[0x16];
} Payload;

typedef struct Node {
    char pad_00[0x24];
    Payload *payload_24;
} Node;

extern void battle_command_set_ang1_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern Node *battle_task_node_create(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_set_ang1_fp_start(Resource *resource, Context *context) {
    ResourceValue *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        Node *node = battle_task_node_create(battle_command_set_ang1_task);
        Payload *payload;

        arena_allocate_filled(&node->payload_24, 0x98, 0);
        payload = node->payload_24;
        payload->context_00 = context;
        payload->value_3C = resource_value->value_30;
        payload->value_40 = resource_value->value_34;
        payload->value_44 = resource_value->value_38;
        payload->value_80 = resource_value->value_00;
    } else {
        return 0;
    }

    return 1;
}

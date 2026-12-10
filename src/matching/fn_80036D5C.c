/* Queues a compatible resource as a callback payload. */
typedef signed short s16;

typedef struct Resource {
    char pad_00[0x0C];
    void *value_0C;
} Resource;

typedef struct ResourceValue {
    s16 value_00;
    char pad_02[0x0E];
    float value_10;
    s16 value_14;
    s16 value_16;
    s16 value_18;
    char pad_1A[2];
    float value_1C;
    s16 value_20;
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
    char pad_04[0x70];
    float value_74;
    float value_78;
    char pad_7C[4];
    s16 value_80;
    s16 value_82;
    s16 value_84;
    char pad_86[0x18];
    s16 value_9E;
    char pad_A0[4];
} Payload;

typedef struct Node {
    char pad_00[0x24];
    Payload *payload_24;
} Node;

extern void battle_cut_carry_actor_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern Node *battle_task_node_create(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_fp_attack_fp_start(Resource *resource, Context *context) {
    ResourceValue *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        Node *node = battle_task_node_create(battle_cut_carry_actor_task);
        Payload *payload;

        arena_allocate_filled(&node->payload_24, 0xA4, 0);
        payload = node->payload_24;
        payload->context_00 = context;
        payload->value_84 = resource_value->value_18;
        payload->value_82 = resource_value->value_16;
        payload->value_80 = resource_value->value_14;
        payload->value_74 = resource_value->value_10;
        payload->value_78 = resource_value->value_1C;
        payload->value_9E = resource_value->value_20;
    } else {
        return 0;
    }

    return 1;
}

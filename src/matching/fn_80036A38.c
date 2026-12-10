/* Queues a compatible resource as a callback payload. */
typedef signed short s16;

typedef struct Resource {
    char pad_00[0x0C];
    void *value_0C;
} Resource;

typedef struct ResourceValue {
    s16 value_00;
    char pad_02[0x0E];
    s16 value_10;
    s16 value_12;
    s16 value_14;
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
    s16 value_04;
    s16 value_06;
    s16 value_08;
    s16 value_0A;
    char pad_0C[8];
} Payload;

typedef struct Node {
    char pad_00[0x24];
    Payload *payload_24;
} Node;

extern void battle_cut_publish_mode_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern Node *battle_task_node_create(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_mot_play_fp_start(Resource *resource, Context *context) {
    ResourceValue *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        Node *node = battle_task_node_create(battle_cut_publish_mode_task);
        Payload *payload;

        arena_allocate_filled(&node->payload_24, 0x14, 0);
        payload = node->payload_24;
        payload->context_00 = context;
        payload->value_04 = resource_value->value_00;
        payload->value_06 = resource_value->value_10;
        payload->value_08 = resource_value->value_12;
        payload->value_0A = resource_value->value_14;
    } else {
        return 0;
    }

    return 1;
}

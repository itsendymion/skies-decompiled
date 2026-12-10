typedef struct Fn80037250Resource {
    char pad_00[0x0C];
    void *value_0C;
} Fn80037250Resource;

typedef struct Fn80037250Inner {
    char pad_00[0x4C];
    void *value_4C;
} Fn80037250Inner;

typedef struct Fn80037250Context {
    char pad_00[0x24];
    Fn80037250Inner *inner_24;
} Fn80037250Context;

typedef struct Fn80037250Payload {
    char pad_00[0x74];
    Fn80037250Context *context_74;
    char pad_78[0x100];
    void *resource_178;
} Fn80037250Payload;

typedef struct Fn80037250Node {
    char pad_00[0x24];
    Fn80037250Payload *payload_24;
} Fn80037250Node;

extern void battle_command_system_camera_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern Fn80037250Node *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_sample_start(Fn80037250Resource *resource,
                 Fn80037250Context *context)
{
    void *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        Fn80037250Node *node = battle_task_node_create_counted(battle_command_system_camera_task);
        Fn80037250Payload *payload;

        arena_allocate_filled(&node->payload_24, 0x17C, 0);
        payload = node->payload_24;
        payload->resource_178 = resource_value;
        payload->context_74 = context;
    } else {
        return 0;
    }

    return 1;
}

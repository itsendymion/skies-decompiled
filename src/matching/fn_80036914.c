typedef struct Fn80036914Resource {
    char pad_00[0x0C];
    void *value_0C;
} Fn80036914Resource;

typedef struct Fn80036914Inner {
    char pad_00[0x4C];
    void *value_4C;
} Fn80036914Inner;

typedef struct Fn80036914Context {
    char pad_00[0x24];
    Fn80036914Inner *inner_24;
} Fn80036914Context;

typedef struct Fn80036914Payload {
    Fn80036914Context *context_00;
    void *resource_04;
    char pad_08[8];
} Fn80036914Payload;

typedef struct Fn80036914Node {
    char pad_00[0x24];
    Fn80036914Payload *payload_24;
} Fn80036914Node;

extern void battle_command_fp_fade_task(void);
extern int battle_command_params_apply_to_actor(void *resource, void *value);
extern Fn80036914Node *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_fp_fade_fp_start(Fn80036914Resource *resource,
                 Fn80036914Context *context)
{
    void *resource_value = resource->value_0C;

    if (battle_command_params_apply_to_actor(resource_value, context->inner_24->value_4C) != 0) {
        Fn80036914Node *node = battle_task_node_create_counted(battle_command_fp_fade_task);
        Fn80036914Payload *payload;

        arena_allocate_filled(&node->payload_24, 0x10, 0);
        payload = node->payload_24;
        payload->context_00 = context;
        payload->resource_04 = resource_value;
    } else {
        return 0;
    }

    return 1;
}

typedef signed char s8;
typedef signed short s16;

typedef struct Fn800316F8Source {
    char pad_00[0x3C];
    s16 value_3C;
    s16 value_3E;
    s16 value_40;
} Fn800316F8Source;

typedef struct Fn800316F8Inner {
    char pad_00[0x4C];
    Fn800316F8Source *source_4C;
} Fn800316F8Inner;

typedef struct Fn800316F8Context {
    char pad_00[0x24];
    Fn800316F8Inner *inner_24;
} Fn800316F8Context;

typedef struct Fn800316F8Payload {
    s8 action_00;
    char pad_01;
    s16 value_02;
    s16 value_04;
    s16 value_06;
    char pad_08[4];
    Fn800316F8Context *context_0C;
} Fn800316F8Payload;

typedef struct Fn800316F8Node {
    char pad_00[0x24];
    Fn800316F8Payload *payload_24;
} Fn800316F8Node;

extern void battle_actor_action_work_item(void);
extern Fn800316F8Node *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_actor_start_action_work(Fn800316F8Context *context, s8 action) {
    Fn800316F8Source *source = context->inner_24->source_4C;
    Fn800316F8Node *node = battle_task_node_create_counted(battle_actor_action_work_item);
    Fn800316F8Payload *payload;

    arena_allocate_filled(&node->payload_24, 0x10, 0);
    payload = node->payload_24;
    payload->value_02 = source->value_3C;
    payload->value_04 = source->value_3E;
    payload->value_06 = source->value_40;
    payload->action_00 = action;
    payload->context_0C = context;
}

typedef signed char s8;
typedef signed short s16;

typedef struct BattleActorStartActionWorkSource {
    char pad_00[0x3C];
    s16 value_3C;
    s16 value_3E;
    s16 value_40;
} BattleActorStartActionWorkSource;

typedef struct BattleActorStartActionWorkInner {
    char pad_00[0x4C];
    BattleActorStartActionWorkSource *source_4C;
} BattleActorStartActionWorkInner;

typedef struct BattleActorStartActionWorkContext {
    char pad_00[0x24];
    BattleActorStartActionWorkInner *inner_24;
} BattleActorStartActionWorkContext;

typedef struct BattleActorStartActionWorkPayload {
    s8 action_00;
    char pad_01;
    s16 value_02;
    s16 value_04;
    s16 value_06;
    char pad_08[4];
    BattleActorStartActionWorkContext *context_0C;
} BattleActorStartActionWorkPayload;

typedef struct BattleActorStartActionWorkNode {
    char pad_00[0x24];
    BattleActorStartActionWorkPayload *payload_24;
} BattleActorStartActionWorkNode;

extern void battle_actor_action_work_item(void);
extern BattleActorStartActionWorkNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_actor_start_action_work(BattleActorStartActionWorkContext *context, s8 action) {
    BattleActorStartActionWorkSource *source = context->inner_24->source_4C;
    BattleActorStartActionWorkNode *node = battle_task_node_create_counted(battle_actor_action_work_item);
    BattleActorStartActionWorkPayload *payload;

    arena_allocate_filled(&node->payload_24, 0x10, 0);
    payload = node->payload_24;
    payload->value_02 = source->value_3C;
    payload->value_04 = source->value_3E;
    payload->value_06 = source->value_40;
    payload->action_00 = action;
    payload->context_0C = context;
}

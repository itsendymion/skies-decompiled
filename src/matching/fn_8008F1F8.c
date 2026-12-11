typedef struct BattleCommandStartFadeAndHoldOwner {
    char pad_00[0x24];
    void *state_24;
} BattleCommandStartFadeAndHoldOwner;

typedef struct BattleCommandStartFadeAndHoldNode {
    char pad_00[0x0C];
    void *resource_0C;
} BattleCommandStartFadeAndHoldNode;

typedef struct BattleCommandStartFadeAndHoldSpawn {
    char pad_00[0x24];
    void *payload_24;
} BattleCommandStartFadeAndHoldSpawn;

typedef struct BattleCommandStartFadeAndHoldPayload {
    BattleCommandStartFadeAndHoldOwner *owner_00;
    void *resource_04;
} BattleCommandStartFadeAndHoldPayload;

extern int battle_command_params_apply_to_actor(void *resource, void *state);
extern BattleCommandStartFadeAndHoldSpawn *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void **destination, int size, int flags);
extern void battle_fade_and_hold_task(void);

int battle_command_start_fade_and_hold(BattleCommandStartFadeAndHoldNode *node, BattleCommandStartFadeAndHoldOwner *owner) {
    void *resource = node->resource_0C;
    void *state = *(void **)((char *)owner->state_24 + 0x4C);
    BattleCommandStartFadeAndHoldSpawn *spawn;
    BattleCommandStartFadeAndHoldPayload *payload;

    if (battle_command_params_apply_to_actor(resource, state) != 0) {
        spawn = battle_task_node_create_counted(battle_fade_and_hold_task);
        arena_allocate_filled(&spawn->payload_24, 0x28, 0);
        payload = spawn->payload_24;
        payload->owner_00 = owner;
        payload->resource_04 = resource;
    } else {
        return 0;
    }
    return 1;
}

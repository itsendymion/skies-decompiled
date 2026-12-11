typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ActorScriptStateFreeEntry {
    const char *value_00;
    u32 value_04;
    u32 value_08;
    u8 pad_0c[0x08];
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} ActorScriptStateFreeEntry;

typedef struct ActorScriptStateFreeTriple {
    const char *value_00;
    u32 value_04;
    u32 value_08;
} ActorScriptStateFreeTriple;

typedef struct ActorScriptStateFreeState {
    u32 value_00;
    void *callback_arg;
    void *resource_08;
    u8 pad_0c[0x3c];
    u32 value_48;
    u32 value_4c;
    u32 value_50;
    u32 value_54;
    u32 value_58;
    u32 value_5c;
    u8 pad_60[0x14];
    const char **lookup_key;
    ActorScriptStateFreeTriple values_78;
    struct ActorScriptStateFreeStateNode *node_84;
    u8 pad_88[0x0c];
    u32 value_94;
    u8 pad_98[0x48];
    void *resource_e0;
    u8 pad_e4[0x48];
    u32 value_12c;
    u8 pad_130[0x1ec];
    void (*callback_31c)(void *, void *);
} ActorScriptStateFreeState;

typedef struct ActorScriptStateFreeNodeValue {
    u8 pad_00[0x2c];
    ActorScriptStateFreeEntry *entry_2c;
} ActorScriptStateFreeNodeValue;

typedef struct ActorScriptStateFreeNode {
    u8 pad_00[0x20];
    ActorScriptStateFreeNodeValue *value_20;
} ActorScriptStateFreeNode;

typedef struct ActorScriptStateFreeStateNode {
    u8 pad_00[0x2c];
    ActorScriptStateFreeEntry *entry_2c;
} ActorScriptStateFreeStateNode;

typedef struct ActorScriptStateFreeTableEntry {
    u32 active;
    u32 identifier;
} ActorScriptStateFreeTableEntry;

typedef struct ActorScriptStateFreeTable {
    u8 pad_00[0x18];
    ActorScriptStateFreeTableEntry entries[0x100];
} ActorScriptStateFreeTable;

typedef struct ActorScriptStateFreeOwner {
    u8 pad_000[0x17a];
    u16 id_17a;
    u8 pad_17c[0x4c];
    ActorScriptStateFreeNode *owner_1c8;
    u8 pad_1cc[0x08];
    u32 value_1d4;
    ActorScriptStateFreeState *state_1d8;
    u8 pad_1dc[0x1f8];
} ActorScriptStateFreeOwner;

extern void actor_script_reset_finish(ActorScriptStateFreeOwner *owner);
extern ActorScriptStateFreeEntry *actor_chain_find_texture_name(ActorScriptStateFreeOwner *owner, const char **key);
extern void arena_free_list0(void *resource);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void script_task_destruct_by_id(u16 id);
extern s16 script_slot_find_by_id(u16 id);
extern ActorScriptStateFreeTable field_script_state;

void actor_script_state_free(ActorScriptStateFreeOwner *owner)
{
    ActorScriptStateFreeState *state = owner->state_1d8;
    void *resource;
    ActorScriptStateFreeEntry *entry;
    s16 index;

    if (state == 0) {
        return;
    }

    resource = state->resource_08;
    actor_script_reset_finish(owner);

    if (state->node_84 != 0 && state->node_84->entry_2c != 0) {
        state->node_84->entry_2c->value_14 = state->value_48;
        state->node_84->entry_2c->value_18 = state->value_4c;
        state->node_84->entry_2c->value_1c = state->value_50;
    }

    state->value_5c = 0;
    state->value_58 = 0;
    state->value_54 = 0;
    state->value_12c = 0;
    state->resource_e0 = 0;
    state->value_94 = 0;

    if (state->values_78.value_00 != 0 && state->lookup_key != 0) {
        entry = actor_chain_find_texture_name(owner, state->lookup_key);
        *(ActorScriptStateFreeTriple *)entry = state->values_78;
    }

    if (state->callback_31c != 0 && resource != 0) {
        state->callback_31c(state->callback_arg, resource);
    }

    if (state->resource_08 != 0) {
        arena_free_list0(state->resource_08);
        state->resource_08 = 0;
    }

    if (owner->state_1d8 != 0 && owner->owner_1c8 != 0 &&
        owner->owner_1c8->value_20 != 0) {
        texture_cache_release_list(owner->owner_1c8->value_20, 0);
    }

    if (owner->state_1d8 != 0) {
        arena_free_list0(owner->state_1d8);
        owner->state_1d8 = 0;
    }

    script_task_destruct_by_id(owner->id_17a);
    index = script_slot_find_by_id(owner->id_17a);
    if (index != -1) {
        field_script_state.entries[index].active = 0;
    }
    owner->value_1d4 = 0;
}

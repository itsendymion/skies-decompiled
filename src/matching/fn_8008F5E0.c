typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn8008F5E0Node {
    struct Fn8008F5E0Node* previous_00;
    struct Fn8008F5E0Node* next_04;
    void* value_08;
    void* value_0C;
    s16 key_10;
} Fn8008F5E0Node;

typedef struct Fn8008F5E0State {
    char pad_00[0x14];
    s16 slot_count_14;
} Fn8008F5E0State;

typedef struct Fn8008F5E0Owner {
    char pad_00[0x24];
    Fn8008F5E0State* state_24;
} Fn8008F5E0Owner;

extern Fn8008F5E0Owner* battle_character_find_by_id_or_first(s8 index);
extern void arena_allocate_filled(void* destination, s32 size, s32 value);
extern void arena_free_list0_clone(void* pointer);
extern Fn8008F5E0Node* battle_keyed_node_find(Fn8008F5E0Node* node, s32 key);
extern Fn8008F5E0Node* battle_keyed_list_tail(Fn8008F5E0Node* node);

extern s16* battle_keyed_list_values[];
extern Fn8008F5E0Node* battle_keyed_lists[];

s32 battle_keyed_node_insert(s16 index, s32 key) {
    Fn8008F5E0State* state = battle_character_find_by_id_or_first((s8)index)->state_24;
    Fn8008F5E0Node* node;
    Fn8008F5E0Node* tail;
    s32 slot;

    if ((s16)key == 0) {
        return 0;
    }

    if (battle_keyed_lists[index] == 0) {
        arena_allocate_filled(&battle_keyed_lists[index], 0x14, 0);
        if (battle_keyed_lists[index] == 0) {
            return 0;
        }
        arena_allocate_filled(&battle_keyed_list_values[index], state->slot_count_14 * 2, 0);
        if (battle_keyed_list_values[index] == 0) {
            arena_free_list0_clone(battle_keyed_lists[index]);
            battle_keyed_lists[index] = 0;
            return 0;
        }
        node = battle_keyed_lists[index];
    } else {
        if (battle_keyed_node_find(battle_keyed_lists[index], key) != 0) {
            return 0;
        }
        tail = battle_keyed_list_tail(battle_keyed_lists[index]);
        arena_allocate_filled(&tail->next_04, 0x14, 0);
        if (tail->next_04 == 0) {
            return 0;
        }
        node = tail->next_04;
        node->previous_00 = tail;
    }

    node->key_10 = key;
    node->value_08 = 0;
    for (slot = 0; slot < state->slot_count_14; slot++) {
        if (battle_keyed_list_values[index][slot] == 0) {
            battle_keyed_list_values[index][slot] = key;
            break;
        }
    }
    return 1;
}

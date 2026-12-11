typedef signed int s32;
typedef signed short s16;

typedef struct BattleKeyedNodeRemoveNode {
    struct BattleKeyedNodeRemoveNode* previous_00;
    struct BattleKeyedNodeRemoveNode* next_04;
} BattleKeyedNodeRemoveNode;

extern BattleKeyedNodeRemoveNode* battle_keyed_lists[];
extern void* battle_keyed_list_values[];
extern BattleKeyedNodeRemoveNode* battle_keyed_node_find(BattleKeyedNodeRemoveNode* node, s32 key);
extern void arena_free_list0_clone(void* pointer);

s32 battle_keyed_node_remove(s16 index, s32 key) {
    BattleKeyedNodeRemoveNode* node;

    if (battle_keyed_lists[index] == 0) {
        return 0;
    }
    node = battle_keyed_node_find(battle_keyed_lists[index], key);
    if (node == 0) {
        return 0;
    }
    if (node->previous_00 == 0) {
        if (node->next_04 == 0) {
            battle_keyed_lists[index] = 0;
            arena_free_list0_clone(battle_keyed_list_values[index]);
            battle_keyed_list_values[index] = 0;
        } else {
            battle_keyed_lists[index] = node->next_04;
            battle_keyed_lists[index]->previous_00 = 0;
        }
    } else {
        node->previous_00->next_04 = node->next_04;
    }
    arena_free_list0_clone(node);
    return 1;
}

typedef signed int s32;
typedef signed short s16;

typedef struct BattleKeyedNodeSetValueNode {
    void *field_00;
    struct BattleKeyedNodeSetValueNode *next_04;
    void *field_08;
} BattleKeyedNodeSetValueNode;

extern BattleKeyedNodeSetValueNode *battle_keyed_lists[];
extern BattleKeyedNodeSetValueNode *battle_keyed_node_find(BattleKeyedNodeSetValueNode *node, s32 key);

void battle_keyed_node_set_value(s16 index, s32 key, void *value) {
    BattleKeyedNodeSetValueNode *node;

    node = battle_keyed_node_find(battle_keyed_lists[index], key);
    node->field_08 = value;
}

typedef signed int s32;
typedef signed short s16;

typedef struct Fn8008F288Node {
    void *field_00;
    struct Fn8008F288Node *next_04;
    void *field_08;
} Fn8008F288Node;

extern Fn8008F288Node *battle_keyed_lists[];
extern Fn8008F288Node *battle_keyed_node_find(Fn8008F288Node *node, s32 key);

void battle_keyed_node_set_value(s16 index, s32 key, void *value) {
    Fn8008F288Node *node;

    node = battle_keyed_node_find(battle_keyed_lists[index], key);
    node->field_08 = value;
}

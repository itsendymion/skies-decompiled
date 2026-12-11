typedef unsigned char u8;

typedef struct BattleResourceNodeFindByIdNode {
    u8 pad_00[8];
    void* payload;
    char name[0x2C];
    struct BattleResourceNodeFindByIdNode* next;
} BattleResourceNodeFindByIdNode;

extern BattleResourceNodeFindByIdNode* battle_loaded_resources;

extern void battle_resource_id_format_name(int identifier, void* destination);
extern int fn_8025EF88(const char* left, const char* right);

BattleResourceNodeFindByIdNode* battle_resource_node_find_by_id(int identifier) {
    char name[0x20];
    BattleResourceNodeFindByIdNode* node;

    battle_resource_id_format_name(identifier, name);
    node = battle_loaded_resources;

    if (node->payload == 0) {
        return 0;
    }

    for (;;) {
        if (node->payload != 0 && fn_8025EF88(name, node->name) == 0) {
            return node;
        }

        if (node->next != 0) {
            node = node->next;
        } else {
            return 0;
        }
    }
}

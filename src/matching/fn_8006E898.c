typedef unsigned char u8;

typedef struct Fn8006E898Node {
    u8 pad_00[8];
    void* payload;
    char name[0x2C];
    struct Fn8006E898Node* next;
} Fn8006E898Node;

extern Fn8006E898Node* battle_loaded_resources;

extern int fn_8025EF88(const char* left, const char* right);

int battle_resource_node_name_exists(const char* name) {
    Fn8006E898Node* node = battle_loaded_resources;

    if (node->payload == 0) {
        return 0;
    }

    for (;;) {
        if (node->payload != 0 && fn_8025EF88(name, node->name) == 0) {
            return 1;
        }

        if (node->next != 0) {
            node = node->next;
        } else {
            return 0;
        }
    }
}

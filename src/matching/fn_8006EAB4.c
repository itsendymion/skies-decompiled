typedef struct Node {
    char pad_00[0x4];
    signed short state_04;
    char pad_06[0x2];
    void *payload_08;
    char pad_0C[0x2C];
    struct Node *next_38;
} Node;

extern Node *battle_loaded_resources;

/* Returns 1 when `arg0` is in the battle_loaded_resources resource list with exactly
   one reference, else 0. */
int battle_resource_has_single_reference(Node *arg0) {
    Node *node;

    node = battle_loaded_resources;
    if (node->payload_08 == 0) {
        return 0;
    }

    while (1) {
        Node *next;

        if (node == arg0) {
            return node->state_04 == 1;
        }

        next = node->next_38;
        if (next != 0) {
            node = next;
            continue;
        } else {
            break;
        }
    }

    return 0;
}

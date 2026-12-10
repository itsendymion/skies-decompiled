typedef unsigned short u16;

typedef struct Fn800B2DC0Node {
    unsigned char pad_00[0x48];
    float field_48;
    float field_4c;
    float field_50;
    u16 field_54;
    u16 field_56;
    unsigned char pad_58[0x7c - 0x58];
    struct Fn800B2DC0Node* next_7c;
} Fn800B2DC0Node;

typedef struct Fn800B2DC0Child {
    unsigned char pad_000[0x108];
    Fn800B2DC0Node* node_108;
} Fn800B2DC0Child;

typedef struct Fn800B2DC0Root {
    unsigned char pad_000[0x268];
    Fn800B2DC0Child* child_268;
} Fn800B2DC0Root;

/* Finds node `index` of the child's list and arms it. A nonzero amount starts
 * a timed state: the remaining float is one minus the current one, kept at or
 * above 0.001; an expired current value resets both floats. A zero amount
 * resets the node to the idle state. Returns 1 when the node exists. */
int radial_mesh_node_start_change(Fn800B2DC0Root* root, int index, int amount, u16 value, float field_4c) {
    Fn800B2DC0Child* child = root->child_268;
    int current_index = 0;
    Fn800B2DC0Node* node;

    if ((node = child->node_108) == 0) {
        return 0;
    }

    while (current_index < index && node != 0) {
        node = node->next_7c;
        current_index++;
    }

    if (node != 0) {
        if (amount != 0) {
            node->field_54 = -amount;
            node->field_56 = value;
            if (node->field_48 > 0.0f) {
                node->field_50 = 1.0f - node->field_48;
                if (node->field_50 < 0.001f) {
                    node->field_50 = 0.001f;
                }
            } else {
                node->field_50 = 1.0f;
                node->field_48 = 0.0f;
            }
        } else {
            node->field_54 = value;
            node->field_56 = 0;
            node->field_48 = 1.0f;
            node->field_50 = 1.0f;
        }
        node->field_4c = field_4c;
        return 1;
    }

    return 0;
}

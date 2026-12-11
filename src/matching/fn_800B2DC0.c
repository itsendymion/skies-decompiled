typedef unsigned short u16;

typedef struct RadialMeshNodeStartChangeNode {
    unsigned char pad_00[0x48];
    float field_48;
    float field_4c;
    float field_50;
    u16 field_54;
    u16 field_56;
    unsigned char pad_58[0x7c - 0x58];
    struct RadialMeshNodeStartChangeNode* next_7c;
} RadialMeshNodeStartChangeNode;

typedef struct RadialMeshNodeStartChangeChild {
    unsigned char pad_000[0x108];
    RadialMeshNodeStartChangeNode* node_108;
} RadialMeshNodeStartChangeChild;

typedef struct RadialMeshNodeStartChangeRoot {
    unsigned char pad_000[0x268];
    RadialMeshNodeStartChangeChild* child_268;
} RadialMeshNodeStartChangeRoot;

/* Finds node `index` of the child's list and arms it. A nonzero amount starts
 * a timed state: the remaining float is one minus the current one, kept at or
 * above 0.001; an expired current value resets both floats. A zero amount
 * resets the node to the idle state. Returns 1 when the node exists. */
int radial_mesh_node_start_change(RadialMeshNodeStartChangeRoot* root, int index, int amount, u16 value, float field_4c) {
    RadialMeshNodeStartChangeChild* child = root->child_268;
    int current_index = 0;
    RadialMeshNodeStartChangeNode* node;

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

typedef unsigned short u16;

extern const float lbl_80348E70;

typedef struct RadialMeshNodeResetNode {
    unsigned char pad_00[0x48];
    float field_48;
    unsigned char pad_4c[0x50 - 0x4c];
    float field_50;
    u16 field_54;
    u16 field_56;
    unsigned char pad_58[0x7c - 0x58];
    struct RadialMeshNodeResetNode* next_7c;
} RadialMeshNodeResetNode;

typedef struct RadialMeshNodeResetChild {
    unsigned char pad_000[0x108];
    RadialMeshNodeResetNode* node_108;
} RadialMeshNodeResetChild;

typedef struct RadialMeshNodeResetRoot {
    unsigned char pad_000[0x268];
    RadialMeshNodeResetChild* child_268;
} RadialMeshNodeResetRoot;

int radial_mesh_node_reset(RadialMeshNodeResetRoot* root, int index, u16 value) {
    RadialMeshNodeResetChild* child = root->child_268;
    int current_index = 0;
    RadialMeshNodeResetNode* node;
    int result = 0;

    if ((node = child->node_108) == 0) {
        return result;
    }

    while (current_index < index && node != 0) {
        node = node->next_7c;
        current_index++;
    }

    if (node != 0) {
        float one;

        node->field_54 = value;
        one = lbl_80348E70;
        node->field_56 = result;
        node->field_48 = one;
        node->field_50 = one;
        result = 1;
        return result;
    }

    return result;
}

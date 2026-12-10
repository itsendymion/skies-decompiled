typedef unsigned short u16;

extern const float lbl_80348E70;

typedef struct Fn800B2E84Node {
    unsigned char pad_00[0x48];
    float field_48;
    unsigned char pad_4c[0x50 - 0x4c];
    float field_50;
    u16 field_54;
    u16 field_56;
    unsigned char pad_58[0x7c - 0x58];
    struct Fn800B2E84Node* next_7c;
} Fn800B2E84Node;

typedef struct Fn800B2E84Child {
    unsigned char pad_000[0x108];
    Fn800B2E84Node* node_108;
} Fn800B2E84Child;

typedef struct Fn800B2E84Root {
    unsigned char pad_000[0x268];
    Fn800B2E84Child* child_268;
} Fn800B2E84Root;

int radial_mesh_node_reset(Fn800B2E84Root* root, int index, u16 value) {
    Fn800B2E84Child* child = root->child_268;
    int current_index = 0;
    Fn800B2E84Node* node;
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

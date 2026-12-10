typedef struct LookupNode {
    char pad_00[0x04];
    void *block_04;
    int state_08;
    char pad_0C[0x24];
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern void *file_request_take_result(void *owner);

static inline LookupNode *find_node(void *block) {
    LookupNode *node;

    node = field_data_registry;
    while (node != 0) {
        if (node->block_04 == block) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

void *field_data_take_result(void *owner) {
    void *block;

    block = file_request_take_result(owner);
    if (block != 0) {
        find_node(block)->state_08 = 0;
    }
    return block;
}

typedef struct LookupNode {
    void *field_00;
    void *block_04;
    void *pending_08;
    char key_0C[0x24];
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern unsigned int field_data_registry_count;

extern void file_path_join_or_split(char *path, char *parent, char *basename);
extern int string_compare_no_case(char *lhs, char *rhs);
extern int fn_8025EF88(char *lhs, char *rhs);
extern void file_request_cancel_owner(void *request);
extern void arena_free_list0_clone(void *ptr);
extern void field_data_teardown(void *block);

static inline LookupNode *find_node(char *key) {
    LookupNode *node;

    node = field_data_registry;
    while (node != 0) {
        if (string_compare_no_case(key, node->key_0C) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

static inline void remove_node(char *path) {
    LookupNode *node;
    LookupNode **link;

    link = &field_data_registry;
    node = field_data_registry;
    while (node != 0) {
        if (fn_8025EF88(node->key_0C, path) == 0) {
            *link = node->next_30;
            arena_free_list0_clone(node);
            field_data_registry_count--;
            break;
        }
        link = &node->next_30;
        node = node->next_30;
    }
}

void field_data_release_path(char *path) {
    char key[0x20];
    LookupNode *node;

    file_path_join_or_split(path, 0, key);
    node = find_node(key);
    if (node != 0) {
        if (node->block_04 != 0) {
            field_data_teardown(node->block_04);
            return;
        }

        if (node->pending_08 != 0) {
            file_request_cancel_owner(node->pending_08);
            node->pending_08 = 0;
        }

        remove_node(path);
    }
}

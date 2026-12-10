typedef struct LookupNode {
    void *field_00;
    void *block_04;
    char pad_08[0x04];
    char key_0C[0x24];
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern void file_path_join_or_split(char *path, char *parent, char *basename);
extern int string_compare_no_case(char *lhs, char *rhs);

LookupNode *field_data_find_node(char *path) {
    char key[0x20];
    LookupNode *node;

    file_path_join_or_split(path, 0, key);
    node = field_data_registry;
    while (node != 0) {
        if (string_compare_no_case(key, node->key_0C) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

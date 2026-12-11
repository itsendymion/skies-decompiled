typedef struct FieldDataRegisterNode {
    int id00;
    void *value04;
    int field08;
    char name0C[0x20];
    int mode2C;
    struct FieldDataRegisterNode *next30;
} FieldDataRegisterNode;

extern unsigned int field_data_registry_count;
extern FieldDataRegisterNode *field_data_registry;
extern int fn_8025EF88(const char *first, const char *second);
extern void *arena_allocate_tracked(unsigned int size);
extern void file_path_join_or_split(const char *source, int zero, char *destination);

FieldDataRegisterNode *field_data_register(int mode, int id, void *value, const char *name) {
    FieldDataRegisterNode *node;

    node = field_data_registry;
    while (node != 0) {
        if ((node->id00 == id && id != 0x7FFF) ||
            (node->value04 == value && node->value04 != 0)) {
            return 0;
        }
        if (name != 0) {
            if (fn_8025EF88(node->name0C, name) == 0) {
                return 0;
            }
        }
        node = node->next30;
    }

    node = arena_allocate_tracked(0x34);
    if (name != 0) {
        file_path_join_or_split(name, 0, node->name0C);
    } else {
        node->name0C[0] = 0;
    }
    node->id00 = id;
    node->value04 = value;
    node->field08 = 0;
    node->mode2C = mode;
    node->next30 = field_data_registry;
    field_data_registry = node;
    field_data_registry_count++;
    return node;
}

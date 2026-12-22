typedef unsigned short u16;

typedef struct LookupNode {
    void *field_00;
    void *block_04;
    char pad_08[0x04];
    char key_0C[0x24];
    struct LookupNode *next_30;
} LookupNode;

extern LookupNode *field_data_registry;
extern char *field_directory;
extern const char lookup_block_path_format[];
extern void *field_data_register(int, u16, void *, void *);
extern int file_exists_on_disc(char *);
extern int fn_8025CB24(char *, const char *, ...);
extern char *fn_8025F120(char *, const char *);
extern void *model_load_with_textures(char *);
extern void ground_links_wire(int value, void *block);
extern void field_data_spawn_objects(void *block);
extern void light_area_mark_file(void *block);
extern void file_path_join_or_split(char *path, char *parent, char *basename);
extern int string_compare_no_case(char *lhs, char *rhs);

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

static inline void *load_lookup_block(char *path, int value)
{
    char resolved_path[0x40];
    char key[0x20];
    void *block;

    field_data_register(0, (u16)value, 0, path);
    if (file_exists_on_disc(path) == 0) {
        fn_8025CB24(resolved_path, lookup_block_path_format, field_directory);
    } else {
        fn_8025F120(resolved_path, path);
    }
    block = model_load_with_textures(resolved_path);

    if ((u16)value != 0x7FFF) {
        ground_links_wire(value, block);
    }
    field_data_spawn_objects(block);
    light_area_mark_file(block);
    file_path_join_or_split(path, 0, key);
    find_node(key)->block_04 = block;
    return block;
}

void *field_data_load_sync(char *path, int value)
{
    return load_lookup_block(path, value);
}

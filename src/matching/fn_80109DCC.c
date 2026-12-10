typedef unsigned short u16;

typedef struct LookupNode {
    void* field_00;
    void* block_04;
    char pad_08[0x04];
    char key_0C[0x24];
    struct LookupNode* next_30;
} LookupNode;

typedef struct LookupRequest {
    char* path_00;
    void* block_04;
} LookupRequest;

extern LookupNode* field_data_registry;
extern void* model_load_register_textures(void* block);
extern void ground_links_wire(int value, void* block);
extern void field_data_spawn_objects(void* block);
extern void light_area_mark_file(void* block);
extern void file_path_join_or_split(char* path, char* parent, char* basename);
extern int string_compare_no_case(char* lhs, char* rhs);

static inline LookupNode* find_node(char* key) {
    LookupNode* node = field_data_registry;

    while (node != 0) {
        if (string_compare_no_case(key, node->key_0C) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

static inline void publish_block(void* block, char* path, u16 value) {
    char key[0x20];

    if (value != 0x7FFF) {
        ground_links_wire(value, block);
    }
    field_data_spawn_objects(block);
    light_area_mark_file(block);
    file_path_join_or_split(path, 0, key);
    find_node(key)->block_04 = block;
}

void field_data_publish_read(u16 value, LookupRequest* request) {
    request->block_04 = model_load_register_textures(request->block_04);
    publish_block(request->block_04, request->path_00, value);
}

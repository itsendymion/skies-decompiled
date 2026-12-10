typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8006E924Node Fn8006E924Node;

struct Fn8006E924Node {
    u32 identifier_00;
    s16 state_04;
    u16 field_06;
    void *payload_08;
    char name_0C[0x28];
    Fn8006E924Node *previous_34;
    Fn8006E924Node *next_38;
};

extern Fn8006E924Node *battle_loaded_resources;

extern void *arena_allocate_tracked(u32 size);
extern void *model_load_register_textures(void *payload);
extern void battle_model_skip_chunk_headers(Fn8006E924Node *node);
extern void battle_model_load_by_path(const char *source, const char *name,
                        Fn8006E924Node *node);
extern int fn_8025EF88(const char *left, const char *right);
extern char *fn_8025F120(char *destination, const char *source);
extern void *memset(void *destination, int value, u32 size);

s16 battle_resource_node_find_or_load(void *source, const char *name,
                Fn8006E924Node **out, void *payload) {
    Fn8006E924Node *next;
    Fn8006E924Node *node;

    node = battle_loaded_resources;
    if (node->payload_08 == 0) {
        if (payload == 0) {
            battle_model_load_by_path(source, name, node);
        } else {
            node->payload_08 = model_load_register_textures(payload);
            battle_model_skip_chunk_headers(node);
        }

        fn_8025F120(node->name_0C, name);
        node->state_04 = 1;
        *out = node;
        return node->state_04;
    }

    for (;;) {
        if (node->payload_08 != 0 &&
            fn_8025EF88(name, node->name_0C) == 0) {
            *out = node;
            node->state_04++;
            return node->state_04;
        }

        if (node->next_38 != 0) {
            node = node->next_38;
        } else {
            node->next_38 = arena_allocate_tracked(0x44);
            next = node->next_38;
            memset(next, 0, 0x44);
            next->previous_34 = node;

            if (payload == 0) {
                battle_model_load_by_path(source, name, next);
            } else {
                next->payload_08 = model_load_register_textures(payload);
                battle_model_skip_chunk_headers(next);
            }

            fn_8025F120(next->name_0C, name);
            next->state_04 = 1;
            *out = next;
            return next->state_04;
        }
    }
}

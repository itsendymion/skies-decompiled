typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80222C80Node Fn80222C80Node;

struct Fn80222C80Node {
    u32 flags_00;
    u8 pad_04[0x28];
    Fn80222C80Node *child_2C;
    Fn80222C80Node *next_30;
};

typedef struct Fn80222C80Model {
    u8 pad_00[0x08];
    Fn80222C80Node root_08;
} Fn80222C80Model;

typedef struct Fn80222C80Resource {
    u8 pad_00[0x04];
    void *owner_04;
    u32 id_08;
    u8 pad_0C[0x04];
    u32 key_10;
    u8 pad_14[0x04];
    void *position_18;
    void *scale_1C;
    void *rotation_20;
} Fn80222C80Resource;

typedef struct Fn80222C80Bridge {
    void *object_00;
    void *tag_04;
} Fn80222C80Bridge;

typedef struct Fn80222C80Source {
    u8 pad_00[0x04];
    u32 id_04;
    u8 pad_08[0x0C];
    Fn80222C80Bridge *bridge_14;
    u8 pad_18[0x0C];
    s8 name_24[0x20];
    u8 position_44[0x18];
    u8 rotation_5C[0x0C];
} Fn80222C80Source;

typedef struct Fn80222C80Owner {
    u8 pad_000[0x38];
    u8 position_38[0x0C];
    u8 rotation_44[0x0C];
    u8 scale_50[0x94];
    Fn80222C80Model *model_E4;
    u8 pad_0E8[0xD4];
    Fn80222C80Resource *resource_1BC;
} Fn80222C80Owner;

extern u32 model_chunk_find_name(s8 *name);
extern Fn80222C80Model *model_file_chunk_kind_and_word4(void *tag);
extern Fn80222C80Resource *collision_list_from_tree(Fn80222C80Node *root);
extern void collision_list_update_world(Fn80222C80Resource *resource);
extern void collision_sorted_node_insert(Fn80222C80Resource *resource);

static inline void set_node_flags(Fn80222C80Node *n, u32 clear, u32 set) {
    n->flags_00 &= ~clear;
    n->flags_00 |= set;
}

Fn80222C80Resource *collision_list_build_attach(Fn80222C80Source *source, Fn80222C80Owner *owner) {
    u32 key;
    Fn80222C80Resource *resource;
    Fn80222C80Model *model;
    s32 depth;
    Fn80222C80Node *node;

    if (owner != 0) {
        owner->resource_1BC = 0;
    }
    key = model_chunk_find_name(source->name_24);
    if (key == 0xFFFFFFFFU || (key >> 16) == 0) {
        return 0;
    }
    resource = 0;
    if (owner != 0) {
        if (owner->model_E4 != 0) {
            model = owner->model_E4;
            resource = owner->resource_1BC = collision_list_from_tree(&model->root_08);
            if (owner->resource_1BC != 0) {
                resource->position_18 = owner->position_38;
                resource->scale_1C = owner->scale_50;
                resource->rotation_20 = owner->rotation_44;
            }
        }
    } else {
        if (source->bridge_14->object_00 != 0) {
            model = model_file_chunk_kind_and_word4(source->bridge_14->tag_04);
            if (model != 0) {
                resource = collision_list_from_tree(&model->root_08);
                if (resource != 0) {
                    resource->position_18 = source->position_44;
                    resource->scale_1C = source->rotation_5C;
                }
            }
        }
    }
    if (resource != 0) {
        if (owner != 0) {
            resource->owner_04 = owner;
        } else {
            resource->owner_04 = 0;
        }
        resource->id_08 = source->id_04;
        resource->key_10 = key;
        collision_list_update_world(resource);
        collision_sorted_node_insert(resource);
        depth = 0;
        for (node = &model->root_08; depth != 1 && node != 0; node = node->child_2C) {
            depth++;
        }
        for (; node != 0; node = node->next_30) {
            set_node_flags(node, 0, 8);
        }
    }
    return resource;
}

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef struct List { u8 unknown[0x10]; u32 offset; } List;
typedef struct Child { u8 unknown[0x44]; s32 references; } Child;
typedef struct Record { u8 unknown[0xC]; Child *child; s32 references; } Record;
typedef struct Resource { u8 *name; u8 *data; Record *record; } Resource;
typedef struct Node { u8 name[0x20]; Resource resource; u32 unknown; struct Node *next; } Node;
extern Node *loaded_texture_list;
extern int text_heap;
extern s32 loaded_texture_count;
extern s32 string_compare_no_case(Node *node, s8 *name);
extern void heap_free(int heap_index, void *allocation);
extern s32 render_texture_release_list(Resource **);
static inline Node *find(s8 *name) {
    Node *node;
    node = loaded_texture_list;
    if (node == 0) return 0;
    while (node != 0) {
        if (string_compare_no_case(node, name) == 0) return node;
        node = node->next;
    }
    return 0;
}
static inline Node *lookup(void *data) {
    s8 *name = (s8 *)data;
    return find(name);
}
static inline s32 unlink(s8 *name) {
    Node *node;
    Node **link;
    node = loaded_texture_list;
    link = &loaded_texture_list;
    while (node != 0) {
        if (string_compare_no_case(node, name) == 0) break;
        link = &node->next;
        node = node->next;
    }
    if (node == 0) return 0;
    *link = node->next;
    heap_free(text_heap, node);
    return 1;
}
s32 texture_cache_release_archive(List *list, s32 force) {
    Resource *request[2];
    u8 *entry;
    u32 index;
    s32 result;
    u32 *base;
    Node *node;
    Record *record;
    s32 removed;
    if (list == 0) return -1;
    base = (u32 *)(list->offset + (u32)list);
    request[1] = (Resource *)1;
    result = 1;
    index = 0;
    entry = (u8 *)(base + 1);
    for (; index < *base; entry += 0x2C, index++) {
        node = lookup(entry);
        if (node != 0) {
            Resource *resource = &node->resource;
            request[0] = resource;
            record = resource->record;
            if (record->child != 0) {
                removed = 0;
                if (force == 0) {
                    if (record->references > 1) {
                        record->references--;
                        record->child->references--;
                    } else removed = 1;
                } else {
                    record->references = 1;
                    record->child->references = 1;
                    removed = 1;
                }
                if (removed != 0) {
                    if (unlink((s8 *)entry) == 1) loaded_texture_count--;
                    if (render_texture_release_list(request) == -1) result = -1;
                    else {
                        Resource *cleared = request[0];
                        cleared->name = 0;
                        cleared->data = 0;
                        cleared->record = 0;
                    }
                }
            }
        }
    }
    return result;
}

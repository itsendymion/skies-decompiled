typedef unsigned int u32;
typedef unsigned long size_t;

typedef struct {
    char pad0[0x4];
    u32 key4;
    char pad8[0x60];
} RouteFileDropNodeRecord;
typedef struct { u32 count0; RouteFileDropNodeRecord *records4; } RouteFileDropNodeBlock;
typedef struct RouteFileDropNodeNode {
    int id0;
    RouteFileDropNodeBlock *block4;
    char pad8[0x28];
    struct RouteFileDropNodeNode *next30;
} RouteFileDropNodeNode;

extern RouteFileDropNodeRecord **field_record_index;
extern RouteFileDropNodeNode *field_data_registry;
extern void arena_free_list0_clone(void *ptr);
extern void *memset(void *dest, int value, size_t count);
extern void ship_shared_table_release_finished(void);

void route_file_drop_node(int id, RouteFileDropNodeBlock *target) {
    RouteFileDropNodeNode **link;
    RouteFileDropNodeNode *node;
    RouteFileDropNodeBlock *block;
    u32 count;
    RouteFileDropNodeRecord *record;
    u32 key;

    link = &field_data_registry;
    node = field_data_registry;
    while (node != 0) {
        if (node->block4 == target || node->id0 == id) {
            *link = node->next30;
            arena_free_list0_clone(node);
            break;
        }
        link = &node->next30;
        node = node->next30;
    }
    if (field_record_index != 0) {
        if (field_record_index != 0) {
            memset(field_record_index, 0, 0x40000);
        }
        node = field_data_registry;
        while (node != 0) {
            block = node->block4;
            if (field_record_index != 0 && block != 0) {
                record = block->records4;
                count = block->count0;
                do {
                    key = record->key4;
                    if (key < 0x10000U) {
                        field_record_index[key] = record;
                    }
                    count--;
                    record++;
                } while (count != 0);
            }
            node = node->next30;
        }
        ship_shared_table_release_finished();
    }
}

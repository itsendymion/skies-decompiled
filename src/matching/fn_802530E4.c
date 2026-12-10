typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CacheNode {
    struct CacheNode *previous;
    struct CacheNode *next;
    void (*free_data)(void **data);
    char *name;
    void *data;
    u16 reference_count;
} CacheNode;

typedef struct Cache {
    u8 purge_flag;
    u8 padding[3];
    unsigned long link_offset;
    CacheNode *head;
    CacheNode *tail;
} Cache;

extern int heap_current_index;
extern void heap_free(int heap_index, void *allocation);
extern void fn_80253244(void *list, CacheNode *node);

static inline CacheNode *find_cache_node(Cache *cache, char *name, void *data)
{
    CacheNode *node = cache->head;

    if (data != 0) {
        while (node != 0) {
            if (data == node->data) {
                return node;
            }
            node = node->next;
        }
    } else if (name != 0) {
        while (node != 0) {
            node = node->next;
        }
    }
    return 0;
}

static inline void free_cache_node(CacheNode **node)
{
    if (*node != 0) {
        if ((*node)->free_data != 0) {
            (*node)->free_data(&(*node)->data);
        }
        heap_free(heap_current_index, (*node)->name);
        heap_free(heap_current_index, *node);
        *node = 0;
    }
}

void fn_802530E4(Cache *cache, void *data)
{
    CacheNode *node = find_cache_node(cache, 0, data);

    if (node != 0) {
        if (node->reference_count != 0) {
            node->reference_count--;
        }
        if (node->reference_count == 0 && cache->purge_flag == 0) {
            fn_80253244(&cache->link_offset, node);
            free_cache_node(&node);
        }
    }
}

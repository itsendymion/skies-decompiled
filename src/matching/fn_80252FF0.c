typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;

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

extern s8 fn_802532C8(char *left, char *right);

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
            if (fn_802532C8(name, node->name) == 0) {
                return node;
            }
            node = node->next;
        }
    }
    return 0;
}

void *fn_80252FF0(Cache *cache, char *name)
{
    CacheNode *node = find_cache_node(cache, name, 0);

    if (node != 0) {
        node->reference_count++;
        return node->data;
    }
    return 0;
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TextureCacheReleaseListResource {
    u8 pad_00[0x0C];
    void *owner_0C;
    s32 count_10;
} TextureCacheReleaseListResource;

typedef struct TextureCacheReleaseListEntry {
    s8 *name_00;
    void *field_04;
    TextureCacheReleaseListResource *resource_08;
} TextureCacheReleaseListEntry;

typedef struct TextureCacheReleaseListTable {
    TextureCacheReleaseListEntry *entries_00;
    u32 count_04;
} TextureCacheReleaseListTable;

typedef struct TextureCacheReleaseListNode {
    u8 pad_00[0x30];
    struct TextureCacheReleaseListNode *next_30;
} TextureCacheReleaseListNode;

typedef struct TextureCacheReleaseListOwner {
    u8 pad_00[0x44];
    s32 count_44;
} TextureCacheReleaseListOwner;

extern TextureCacheReleaseListNode *loaded_texture_list;
extern s32 loaded_texture_count;
extern int text_heap;

extern void string_to_lower(char *name);
extern s32 string_compare_no_case(TextureCacheReleaseListNode *node, s8 *name);
extern void heap_free(int heap_index, void *allocation);
extern s32 render_texture_release_list(TextureCacheReleaseListEntry **request);

static inline s32 fn_802275A4_unlink(s8 *name)
{
    TextureCacheReleaseListNode *node;
    TextureCacheReleaseListNode **link;

    node = loaded_texture_list;
    link = &loaded_texture_list;
    while (node != 0) {
        if (string_compare_no_case(node, name) == 0) {
            break;
        }
        link = &node->next_30;
        node = node->next_30;
    }
    if (node == 0) {
        return 0;
    }
    *link = node->next_30;
    heap_free(text_heap, node);
    return 1;
}

s32 texture_cache_release_list(TextureCacheReleaseListTable *table, s32 force)
{
    TextureCacheReleaseListEntry *request[2];
    s8 name[0x28];
    s32 offset;
    u32 i;
    s32 result;
    TextureCacheReleaseListResource *resource;
    s32 removed;
    s8 *destination;
    s32 c;
    s32 length;
    u8 *source;

    if (table == 0 || table->count_04 == 0 || table->entries_00 == 0 ||
        table->entries_00->resource_08 == 0) {
        return -1;
    }
    result = 1;
    request[1] = (TextureCacheReleaseListEntry *)1;
    i = 0;
    offset = 0;
    for (; i < table->count_04; i++) {
        request[0] = (TextureCacheReleaseListEntry *)((u8 *)table->entries_00 + offset);
        source = *(u8 **)((u8 *)table->entries_00 + offset);
        if (source != 0) {
            destination = name;
            length = 0;
            while ((c = *source) != '.' && (s8)c != '\0' && length < 0x20) {
                *destination++ = c;
                length++;
                source++;
            }
            name[length] = '\0';
            string_to_lower((char *)name);
            resource = request[0]->resource_08;
            if (resource != 0 && resource->owner_0C != 0) {
                removed = 0;
                if (force == 0) {
                    if (resource->count_10 > 1) {
                        resource->count_10--;
                        ((TextureCacheReleaseListOwner *)resource->owner_0C)->count_44--;
                    } else {
                        if (fn_802275A4_unlink(name) == 1) {
                            loaded_texture_count--;
                        }
                        removed = 1;
                    }
                } else {
                    if (fn_802275A4_unlink(name) == 1) {
                        resource->count_10 = 1;
                        ((TextureCacheReleaseListOwner *)resource->owner_0C)->count_44 = 1;
                        loaded_texture_count--;
                        removed = 1;
                    }
                }
                if (removed != 0) {
                    if (render_texture_release_list(request) == -1) {
                        result = -1;
                    } else {
                        request[0]->name_00 = 0;
                        request[0]->field_04 = 0;
                        request[0]->resource_08 = 0;
                    }
                }
            }
        }
        offset += 0xC;
    }
    return result;
}

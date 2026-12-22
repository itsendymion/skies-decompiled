typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TextureCacheRegisterListResource {
    u8 pad_00[0x0C];
    struct TextureCacheRegisterListOwner *owner_0C;
    s32 count_10;
} TextureCacheRegisterListResource;

typedef struct TextureCacheRegisterListOwner {
    u8 pad_00[0x44];
    s32 count_44;
    u8 pad_48[0x0C];
    u32 size_54;
} TextureCacheRegisterListOwner;

typedef struct TextureCacheRegisterListEntry {
    char *name_00;
    void *field_04;
    TextureCacheRegisterListResource *resource_08;
} TextureCacheRegisterListEntry;

typedef struct TextureCacheRegisterListTable {
    TextureCacheRegisterListEntry *entries_00;
    u32 count_04;
} TextureCacheRegisterListTable;

typedef struct TextureCacheRegisterListImage {
    s8 name_00[0x20];
    TextureCacheRegisterListEntry entry_20;
} TextureCacheRegisterListImage;

typedef struct TextureCacheRegisterListNode {
    s8 name_00[0x20];
    char *source_20;
    void *field_24;
    TextureCacheRegisterListResource *resource_28;
    u8 pad_2C[4];
    struct TextureCacheRegisterListNode *next_30;
} TextureCacheRegisterListNode;

extern TextureCacheRegisterListNode *loaded_texture_list;
extern s32 loaded_texture_count;
extern s32 texture_serial;
extern int text_heap;
extern const char texture_name_suffix[5];
extern const char texture_file_magic[5];
extern const char texture_file_inner_magic[5];
extern const char texture_list_skip_name[];
extern const char texture_list_replacement_name[];

extern s32 string_compare_no_case(void *lhs, void *rhs);
extern void file_path_join_or_split(char *path, char *parent, s8 *basename);
extern void string_to_lower(s8 *str);
extern s8 *fn_8025ED74(s8 *str, const char *substr);
extern s8 *fn_8025F120(s8 *dst, const char *src);
extern TextureCacheRegisterListOwner *file_open_forward(const s8 *path);
extern void *arena_allocate_tracked(u32 size);
extern s32 file_load_into_buffer_waiting(TextureCacheRegisterListOwner *owner, void *buffer, u32 size);
extern s32 fn_8025EF48(const char *left, const char *right, u32 count);
extern s32 texture_cache_register_gvr(TextureCacheRegisterListEntry *entry, s32 id, void *data);
extern void arena_free_list0_clone(void *buffer);
extern void *words_copy_block(void *dst, const void *src, u32 count);
extern void *heap_allocate_zeroed(int heap_index, u32 size);
extern void stepped_loader_release_forward(TextureCacheRegisterListOwner *owner);

static inline TextureCacheRegisterListNode *fn_80227810_find_by_name(char *name)
{
    TextureCacheRegisterListNode *node;

    node = loaded_texture_list;
    if (node == 0) {
        return 0;
    }
    while (node != 0) {
        if (string_compare_no_case(node->name_00, name) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

static inline TextureCacheRegisterListNode *fn_80227810_find_by_fields(TextureCacheRegisterListEntry *entry)
{
    TextureCacheRegisterListNode *node;

    node = loaded_texture_list;
    if (node == 0) {
        return 0;
    }
    while (node != 0) {
        if (entry->resource_08 == node->resource_28 && entry->field_04 == node->field_24 &&
            string_compare_no_case(entry->name_00, node->source_20) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

static inline s32 fn_80227810_load_entry(TextureCacheRegisterListEntry *entry, TextureCacheRegisterListOwner *owner, s32 id)
{
    u8 *buffer;
    u32 size;
    u8 *data;

    size = owner->size_54;
    buffer = arena_allocate_tracked(size);
    file_load_into_buffer_waiting(owner, buffer, size);
    if (fn_8025EF48((char *)buffer, texture_file_magic, 4) == 0) {
        if (fn_8025EF48((char *)buffer + 0x10, texture_file_inner_magic, 4) == 0) {
            data = buffer + 0x10;
        } else {
            data = buffer + 0x0C;
        }
    } else {
        data = buffer;
    }
    id = texture_cache_register_gvr(entry, id, data);
    arena_free_list0_clone(buffer);
    return id;
}

s32 texture_cache_register_list(TextureCacheRegisterListTable *table)
{
    TextureCacheRegisterListImage image;
    TextureCacheRegisterListEntry *entry;
    TextureCacheRegisterListEntry *saved;
    u32 i;
    s32 result;
    TextureCacheRegisterListNode *node;
    char *source;
    s32 id;
    TextureCacheRegisterListOwner *owner;
    s8 *tail;
    s32 status;
    TextureCacheRegisterListResource *resource;

    if (table == 0 || table->count_04 == 0) {
        return -1;
    }
    entry = table->entries_00;
    saved = &image.entry_20;
    result = 1;
    for (i = 0; i < table->count_04; entry++, i++) {
        node = fn_80227810_find_by_name(entry->name_00);
        if (node != 0) {
            entry->field_04 = node->field_24;
            entry->resource_08 = node->resource_28;
            resource = entry->resource_08;
            resource->count_10++;
            resource->owner_0C->count_44++;
        } else {
            node = fn_80227810_find_by_fields(entry);
            if (node == 0) {
                file_path_join_or_split(entry->name_00, 0, image.name_00);
                string_to_lower(image.name_00);
                tail = fn_8025ED74(image.name_00, texture_name_suffix);
                if (tail == 0) {
                    for (tail = image.name_00; *tail != '\0'; tail++) {
                    }
                    fn_8025F120(tail, texture_name_suffix);
                }
                if (fn_8025ED74(image.name_00, texture_list_skip_name) != 0) {
                    fn_8025F120(image.name_00, texture_list_replacement_name);
                }
                owner = file_open_forward(image.name_00);
                if (entry->field_04 != 0) {
                    id = (s32)entry->resource_08;
                } else {
                    id = texture_serial;
                    texture_serial++;
                }
                *tail = '\0';
                source = entry->name_00;
                status = fn_80227810_load_entry(entry, owner, id);
                if (status == -1) {
                    result = -1;
                }
                entry->name_00 = source;
                words_copy_block(saved, entry, 0x0C);
                node = heap_allocate_zeroed(text_heap, 0x34);
                node->next_30 = loaded_texture_list;
                loaded_texture_list = node;
                words_copy_block(loaded_texture_list, &image, 0x2C);
                string_to_lower(loaded_texture_list->name_00);
                loaded_texture_count++;
                stepped_loader_release_forward(owner);
            }
        }
    }
    return result;
}

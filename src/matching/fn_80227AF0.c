typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TextureCacheRegisterArchiveTextureOwner {
    u8 pad_00[0x0C];
    struct TextureCacheRegisterArchiveTextureParent *parent_0C;
    s32 count_10;
} TextureCacheRegisterArchiveTextureOwner;

typedef struct TextureCacheRegisterArchiveTextureParent {
    u8 pad_00[0x44];
    s32 count_44;
} TextureCacheRegisterArchiveTextureParent;

/* 0x2C-byte table entry: name, registration record, stored size. */
typedef struct TextureCacheRegisterArchiveTextureEntry {
    s8 name_00[0x20];
    u8 registration_20[8];
    s32 size_28;
} TextureCacheRegisterArchiveTextureEntry;

/* Loaded-resource node: a copy of the entry plus a reference count and link. */
typedef struct TextureCacheRegisterArchiveTextureNode {
    u8 pad_00[0x28];
    TextureCacheRegisterArchiveTextureOwner *owner_28;
    s32 refs_2C;
    struct TextureCacheRegisterArchiveTextureNode *next_30;
} TextureCacheRegisterArchiveTextureNode;

typedef struct TextureCacheRegisterArchiveTextureArchive {
    u8 pad_00[0x10];
    u32 offset_10;
} TextureCacheRegisterArchiveTextureArchive;

extern TextureCacheRegisterArchiveTextureNode *loaded_texture_list;
extern s32 loaded_texture_count;
extern s32 texture_serial;
extern void *text_heap;
extern const s8 texture_file_magic[5];
extern const s8 texture_file_inner_magic[5];

extern s32 string_compare_no_case(TextureCacheRegisterArchiveTextureNode *node, s8 *name);
extern s32 fn_8025EF48(const s8 *left, const s8 *right, u32 count);
extern s32 texture_cache_register_gvr(void *registration, s32 index, void *data);
extern TextureCacheRegisterArchiveTextureNode *heap_allocate_zeroed(void *heap, u32 size);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void string_to_lower(TextureCacheRegisterArchiveTextureNode *node);

static inline TextureCacheRegisterArchiveTextureNode *find_entry(TextureCacheRegisterArchiveTextureEntry *entries, s32 index)
{
    TextureCacheRegisterArchiveTextureNode *node;
    s8 *name;

    node = loaded_texture_list;
    if (node == 0) {
        return 0;
    }
    name = entries[index].name_00;
    while (node != 0) {
        if (string_compare_no_case(node, name) == 0) {
            return node;
        }
        node = node->next_30;
    }
    return 0;
}

s32 texture_cache_register_archive_texture(s32 index, TextureCacheRegisterArchiveTextureArchive *archive)
{
    s8 *data;
    s32 size;
    s32 *header;
    TextureCacheRegisterArchiveTextureEntry *entries;
    TextureCacheRegisterArchiveTextureEntry *entry;
    TextureCacheRegisterArchiveTextureNode *node;
    TextureCacheRegisterArchiveTextureOwner *owner;
    s32 count;
    s8 *name;
    s32 offset;
    s32 i;

    header = (s32 *)(archive->offset_10 + (u32)archive);
    count = *header++;
    if (count <= index) {
        return 0;
    }
    entries = (TextureCacheRegisterArchiveTextureEntry *)header;
    node = find_entry((TextureCacheRegisterArchiveTextureEntry *)header, index);
    if (node != 0) {
        node->refs_2C++;
        owner = node->owner_28;
        owner->count_10++;
        owner->parent_0C->count_44++;
        return entries[index].size_28;
    }

    /* The entry data follows the table after zero padding, packed in entry order. */
    name = (s8 *)header + count * 0x2C;
    while (*name == 0) {
        name++;
    }
    offset = 0;
    for (i = 0; i < index; i++) {
        offset += entries[i].size_28;
    }
    data = (s8 *)(offset + (u32)name);
    size = entries[i].size_28;
    if (fn_8025EF48(data, texture_file_magic, 4) == 0) {
        if (fn_8025EF48(data + 0x10, texture_file_inner_magic, 4) == 0) {
            data += 0x10;
        } else {
            data += 0xC;
        }
    }
    entry = &entries[i];
    if (texture_cache_register_gvr(entry->registration_20, texture_serial, data) == -1) {
        return 0;
    }
    texture_serial++;
    node = heap_allocate_zeroed(text_heap, 0x34);
    node->next_30 = loaded_texture_list;
    loaded_texture_list = node;
    words_copy_block(node, entry, 0x2C);
    string_to_lower(loaded_texture_list);
    loaded_texture_count++;
    node->refs_2C++;
    entries[i].size_28 = size;
    return size;
}

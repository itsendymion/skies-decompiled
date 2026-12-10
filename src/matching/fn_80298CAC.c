typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn80298CACObject {
    void *owner;
    u8 pad04[0x40];
    u32 references;
} Fn80298CACObject;

typedef struct Fn80298CACEntry {
    u32 size_code;
    u32 control;
    u32 mode;
    Fn80298CACObject *object;
    u32 references;
    u32 field_14;
} Fn80298CACEntry;

extern Fn80298CACEntry *texture_record_table;

extern s32 render_texture_find_record_by_key(void *owner);
extern s32 render_texture_format_is_palettised(u8 kind);
extern s32 render_texture_find_record_by_key_and_mode(void *owner, u32 mode);
extern s32 render_texture_take_free_record(Fn80298CACEntry **out_entry, void **out_slot);
extern void render_texture_pack_hardware_words(Fn80298CACEntry *entry);

/* Acquires a cache entry for owner. Kinds 8-10 use a per-mode entry, created
 * from the owner's base entry when none exists yet. Returns 1 with the entry
 * index in *out_index, 0 when the owner has no base entry, or -1 when no free
 * entry is left. */
s32 render_texture_acquire_record(void *owner, u32 mode, u8 kind, s32 *out_index)
{
    Fn80298CACEntry *entry;
    s32 base = render_texture_find_record_by_key(owner);
    s32 index;

    if (render_texture_format_is_palettised(kind)) {
        if (base < 0) {
            *out_index = -1;
            return 0;
        }
        index = render_texture_find_record_by_key_and_mode(owner, mode);
        if (index < 0) {
            index = render_texture_take_free_record(&entry, 0);
            if (index < 0) {
                return -1;
            }
            entry->mode = mode;
            entry->object = texture_record_table[base].object;
            entry->object->references++;
            entry->references = 1;
            entry->field_14 = texture_record_table[base].field_14;
            render_texture_pack_hardware_words(entry);
            *out_index = index;
            return 1;
        }
        *out_index = index;
        texture_record_table[index].references++;
        texture_record_table[index].object->references++;
        return 1;
    }
    *out_index = base;
    if (base < 0) {
        return 0;
    }
    texture_record_table[base].references++;
    texture_record_table[base].object->references++;
    return 1;
}

typedef signed int s32;

typedef struct Entry {
    char bytes[0x18];
} Entry;

extern Entry *texture_record_table;

void render_texture_release_record(Entry *entry);

void render_texture_release_record_by_index(s32 index) {
    render_texture_release_record(&texture_record_table[index]);
}

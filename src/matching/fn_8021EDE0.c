typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct EntryTable8021EDE0 {
    void* entries_00;
    u32 count_04;
} EntryTable8021EDE0;

extern int render_texture_bind_current_list(int index);

void status_window_select_texture(EntryTable8021EDE0* table, s16 index) {
    if (table->count_04 <= (u16)index) {
        index = table->count_04 - 1;
    }
    render_texture_bind_current_list(index);
}

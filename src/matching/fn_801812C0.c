typedef signed char s8;
typedef unsigned char u8;

typedef struct QueryEntry {
    int field_00;
    int field_04;
    u8 field_08;
    u8 pad_09[2];
    s8 result_0B;
    void* result_0C;
    u8 pad_10[0x70];
} QueryEntry;

typedef struct QueryIndexState {
    u8 pad_000[0x7C];
    int offset_07C;
} QueryIndexState;

extern QueryIndexState menu_page_records;
extern u8 game_progress[];

extern void inventory_query_run(QueryEntry* entry, s8 selector, int value, int flags,
                        int mode);

int field_menu_selected_member_query_byte(void)
{
    QueryEntry entry;
    s8 selector = (s8)game_progress[menu_page_records.offset_07C + 0x328];

    inventory_query_run(&entry, selector, 0, 0, 2);
    return entry.result_0B;
}

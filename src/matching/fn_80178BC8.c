typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandColumnRebuildPageOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} CommandColumnRebuildPageOwner;

typedef struct CommandColumnRebuildPageItem {
    u8 flags;
    s8 kind;
    u8 pad_02[2];
    s16 value_04;
    s16 id;
    s16 value_08;
    s16 value_0a;
    void *definition;
    void *record_10;
} CommandColumnRebuildPageItem;

typedef struct CommandColumnRebuildPageMenu {
    s32 selected;
    s32 category;
    u8 selector;
    u8 status;
    u8 field_0a;
    u8 pad_0b[5];
    CommandColumnRebuildPageItem items_10[6];
} CommandColumnRebuildPageMenu;

extern u8 *menu_screen_table[];
extern u8 menu_page_records[];
extern s8 game_progress[];
extern CommandColumnRebuildPageOwner *field_menu_root;
extern const float lbl_8034AF7C;
extern const float lbl_8034AF84;
extern const float lbl_8034AFB4;
extern const float lbl_8034AFB8;

extern void panel_record_set_target(void *record, float first, float second);
extern void panel_record_set_position(void *record, float first, float second);
extern void panel_record_reset_to_upper(void *record);
extern void command_column_reset_for_member(void);
extern void command_column_mark_nodes_ready(void);
extern void command_list_entry_init(void *record, s8 selected, s8 index, s8 flag, s8 mode);
extern void inventory_query_run(CommandColumnRebuildPageMenu *menu, s8 selector, int value, int flags, int mode);
extern void field_menu_set_help_text(void *record);

void command_column_rebuild_page(void)
{
    u8 *global;
    s8 *table;
    s32 selected;
    u8 *state;
    u8 *entry;
    s32 i;
    u8 *record;
    CommandColumnRebuildPageMenu menu;

    global = menu_page_records;
    state = field_menu_root->slot_24[0];
    table = game_progress + 0x328;
    selected = table[*(s32 *)(state + 0x24)];
    *(u32 *)(global + 0x7C) = *(s32 *)(state + 0x24);
    record = *(u8 **)(menu_screen_table[*(s32 *)(state + 0x24) + 4] + 0x24) + 8;
    panel_record_set_target(record, lbl_8034AF84, lbl_8034AF7C);
    panel_record_set_position(record, lbl_8034AF84, lbl_8034AF7C);
    panel_record_reset_to_upper(record);
    for (i = 0; i < 7; i++) {
        entry = *(u8 **)(*(u8 **)((u8 *)menu_screen_table + 0x10 + (i + 0x3A) * 4) + 0x24) + 8;
        panel_record_set_target(entry, lbl_8034AFB4, lbl_8034AFB8);
        panel_record_set_position(entry, lbl_8034AFB4, lbl_8034AFB8);
    }
    command_column_reset_for_member();
    command_column_mark_nodes_ready();
    for (i = 0; i < 7; i++) {
        command_list_entry_init(*(void **)(*(u8 **)(menu_screen_table[i + 0x3A + 4] + 0x24) + 0xBC), selected, i - 1, 1, 0);
    }
    inventory_query_run(&menu, (s8)table[*(u32 *)(global + 0x7C)], *(s32 *)(state + 0x14), *(s32 *)(state + 0x44), 1);
    field_menu_set_help_text(menu.items_10[*(s32 *)(state + 4)].record_10);
}

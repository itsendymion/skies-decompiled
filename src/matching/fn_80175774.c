typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef float f32;

/* Selection-screen record, config and query layouts shared with selection_screen_navigate. */

typedef struct Record {
    int first;
    int index;
    u8 pad08[0xC];
    int value14;
    u8 pad18[0x2C];
    int value44;
    u8 pad48[0x24];
    int mode;
} Record;

typedef struct Task {
    u8 pad[0x24];
    void *data;
} Task;

typedef struct Config {
    u8 pad[0x7C];
    int selector;
    u8 pad80[0x344];
    int page;
} Config;

typedef struct Row {
    u8 pad[6];
    s16 id;
    u8 tail[12];
} Row;

typedef struct Query {
    u8 pad[16];
    Row rows[6];
} Query;

/* 0x5C-byte selector entry in game_progress. */
typedef struct Entry {
    u8 pad[15];
    u8 value;
    s16 first;
    s16 second;
    s16 third;
    u8 tail[0x46];
} Entry;

extern Task *field_menu_root;
extern Task *menu_screen_table[];
extern Config menu_page_records;
extern u8 game_progress[];
extern int equipment_changes_shown;
extern const f32 lbl_8034AEC8;
extern const f32 lbl_8034AECC;
extern const f32 lbl_8034AED0;

extern void inventory_query_run(Query *query, s8 selector, int value, int flags,
                        int mode);
extern u8 selection_screen_commit_stub(int value);
extern void party_refresh_summary(void);
extern void field_menu_resolve_resource_slot(int slot);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

/* Commits the highlighted query row for the current page: page 1 toggles the
   confirm markers (slots 0x6D/0x63) and stores the choice and its value into
   the selector entry; pages 2 and 3 toggle the second/third choice, clearing it
   to -1 when the same row is chosen again. */
void selection_screen_commit_row(void)
{
    Query query;
    Config *config = &menu_page_records;
    Record *record = *(Record **)field_menu_root->data;
    int selector = ((s8 *)game_progress + 0x328)[config->selector];
    Entry *entry = (Entry *)game_progress + selector;
    int choice;
    void *marker;

    inventory_query_run(&query, selector, config->page + 1, record->value44, 3);
    choice = query.rows[record->index].id;

    switch (config->page + 1) {
    case 1:
        if (record->mode == 1) {
            equipment_changes_shown = 1;
            marker = (u8 *)menu_screen_table[0x1B4 / 4]->data + 8;
            panel_record_start_two_axis(marker, 6, 4, lbl_8034AEC8, lbl_8034AECC);
            panel_record_set_animation_state(marker, 10, 0);
            marker = (u8 *)menu_screen_table[0x18C / 4]->data + 8;
            panel_record_start_two_axis(marker, 6, -1, lbl_8034AED0, lbl_8034AECC);
            panel_record_set_animation_state(marker, 10, 0);
            record->mode = 6;
            field_menu_resolve_resource_slot(2);
        } else {
            if (equipment_changes_shown == 1) {
                entry->first = choice;
                entry->value = selection_screen_commit_stub(record->value14);
                party_refresh_summary();
                field_menu_resolve_resource_slot(0x16);
            }
            marker = (u8 *)menu_screen_table[0x18C / 4]->data + 8;
            panel_record_start_two_axis(marker, 6, 4, lbl_8034AEC8, lbl_8034AECC);
            panel_record_set_animation_state(marker, 10, 0);
            marker = (u8 *)menu_screen_table[0x1B4 / 4]->data + 8;
            panel_record_start_two_axis(marker, 6, -1, lbl_8034AED0, lbl_8034AECC);
            panel_record_set_animation_state(marker, 10, 0);
            record->mode = 6;
            equipment_changes_shown = 0;
        }
        break;

    case 2:
        if (choice == entry->second) {
            choice = -1;
        }
        entry->second = choice;
        party_refresh_summary();
        if (choice == -1) {
            field_menu_resolve_resource_slot(2);
        } else {
            field_menu_resolve_resource_slot(0x16);
        }
        break;

    case 3:
        if (choice == entry->third) {
            choice = -1;
        }
        entry->third = choice;
        party_refresh_summary();
        if (choice == -1) {
            field_menu_resolve_resource_slot(2);
        } else {
            field_menu_resolve_resource_slot(0x16);
        }
        break;
    }
}

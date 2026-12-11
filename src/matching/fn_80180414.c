typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct MoonberryScreenRefreshForMemberNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} MoonberryScreenRefreshForMemberNode;

typedef struct MoonberryScreenRefreshForMemberOwner {
    u8 pad_00[0x24];
    u8 *holder_24;
} MoonberryScreenRefreshForMemberOwner;

typedef struct MoonberryScreenRefreshForMemberState {
    u8 pad_00[4];
    s32 slot_04;
    u8 pad_08[0x0C];
    s32 field_14;
    s32 field_18;
    u8 pad_1C[8];
    s32 index_24;
    u8 pad_28[0x1C];
    s32 field_44;
} MoonberryScreenRefreshForMemberState;

typedef struct MoonberryScreenRefreshForMemberConfig {
    u8 pad_00[0x7C];
    s32 index_7C;
} MoonberryScreenRefreshForMemberConfig;

typedef struct MoonberryScreenRefreshForMemberRow {
    s32 value_00;
    u8 pad_04[0x10];
} MoonberryScreenRefreshForMemberRow;

typedef struct MoonberryScreenRefreshForMemberEntry {
    u8 pad_00[0x0B];
    s8 field_0B;
    u8 pad_0C[0x14];
    MoonberryScreenRefreshForMemberRow rows_20[5];
    u8 pad_84[4];
} MoonberryScreenRefreshForMemberEntry;

typedef struct MoonberryScreenRefreshForMemberText {
    const char *label_00;
    s32 value_04;
    const char *caption_08;
    s32 field_0C;
    u8 pad_10[4];
    u8 flag_14;
} MoonberryScreenRefreshForMemberText;

typedef struct MoonberryScreenRefreshForMemberTable {
    u8 pad_00[0x10];
    MoonberryScreenRefreshForMemberNode *nodes_10[0xD4];
} MoonberryScreenRefreshForMemberTable;

extern MoonberryScreenRefreshForMemberTable menu_screen_table;
extern MoonberryScreenRefreshForMemberConfig menu_page_records;
extern u8 game_progress[];
extern MoonberryScreenRefreshForMemberOwner *field_menu_root;

extern const f32 lbl_8034B17C;
extern const f32 lbl_8034B188;
extern const f32 lbl_8034B18C;
extern const f32 lbl_8034B190;

extern void panel_record_set_target(void *record, f32 x, f32 y);
extern void panel_record_set_position(void *record, f32 x, f32 y);
extern void panel_record_reset_to_upper(void *record);
extern void moonberry_screen_fill_list(void);
extern void moonberry_screen_show_nodes(void);
extern void command_list_entry_init(void *descriptor, s8 kind, s8 column, s8 mode, s8 flag);
extern void inventory_query_run(MoonberryScreenRefreshForMemberEntry *entry, int kind, s32 arg2, s32 arg3, s32 mode);
extern void field_menu_set_help_text(s32 value);
extern s8 moonberry_owned_count(void);
extern void panel_record_reset_to_lower(void *record);

/* Matching-only emission-order aid: the translation-unit string pool
 * `lbl_802E9640` orders "Moonberries", "Moonberries Left", "Berries Needed";
 * this accessor is dropped by the function selector. */
static const char *fn_80180414_pool(s32 index)
{
    if (index == 0) {
        return "Moonberries";
    }
    if (index == 1) {
        return "Moonberries Left";
    }
    return "Berries Needed";
}

static inline void *node_record(s32 index)
{
    return menu_screen_table.nodes_10[index]->payload_24 + 8;
}

static inline void fn_80180414_fill_needed(MoonberryScreenRefreshForMemberText *text, u8 *selectors)
{
    MoonberryScreenRefreshForMemberEntry record;

    text->label_00 = "Moonberries";
    text->caption_08 = "Berries Needed";
    text->value_04 = moonberry_owned_count();
    inventory_query_run(&record, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
    text->field_0C = record.field_0B;
    text->flag_14 = 0;
}

static inline void fn_80180414_fill_left(MoonberryScreenRefreshForMemberText **slot, u8 *selectors)
{
    MoonberryScreenRefreshForMemberEntry record;
    s32 have;
    MoonberryScreenRefreshForMemberText *text = *slot;

    text->label_00 = "Moonberries Left";
    text->caption_08 = 0;
    inventory_query_run(&record, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
    have = record.field_0B;
    text->value_04 = moonberry_owned_count() - have;
    text->field_0C = -1;
    text->flag_14 = 1;
}

void moonberry_screen_refresh_for_member(void)
{
    MoonberryScreenRefreshForMemberConfig *config = &menu_page_records;
    MoonberryScreenRefreshForMemberEntry entry;
    u8 *selectors;
    s32 kind;
    MoonberryScreenRefreshForMemberState *state;
    s32 i;
    void *record;
    s32 slot;

    state = *(MoonberryScreenRefreshForMemberState **)field_menu_root->holder_24;
    config->index_7C = state->index_24;
    selectors = game_progress + 0x328;
    kind = *(s8 *)&selectors[state->index_24];
    record = menu_screen_table.nodes_10[state->index_24]->payload_24 + 8;
    panel_record_set_target(record, lbl_8034B17C, lbl_8034B188);
    panel_record_set_position(record, lbl_8034B17C, lbl_8034B188);
    panel_record_reset_to_upper(record);
    for (i = 0; i < 7; i++) {
        slot = i + 0x48;
        record = menu_screen_table.nodes_10[slot]->payload_24 + 8;
        panel_record_set_target(record, lbl_8034B18C, lbl_8034B190);
        panel_record_set_position(record, lbl_8034B18C, lbl_8034B190);
    }
    moonberry_screen_fill_list();
    moonberry_screen_show_nodes();
    for (i = 0; i < 7; i++) {
        command_list_entry_init(*(void **)(menu_screen_table.nodes_10[i + 0x48]->payload_24 + 0xBC), kind, (s8)(i - 1), 2, 0);
    }
    inventory_query_run(&entry, (s8)selectors[config->index_7C], 0, state->field_44, 2);
    field_menu_set_help_text(entry.rows_20[state->slot_04].value_00);

    fn_80180414_fill_needed(*(MoonberryScreenRefreshForMemberText **)(menu_screen_table.nodes_10[0x6A]->payload_24 + 0xBC), selectors);
    fn_80180414_fill_left((MoonberryScreenRefreshForMemberText **)(menu_screen_table.nodes_10[0x6B]->payload_24 + 0xBC), selectors);

    state = *(MoonberryScreenRefreshForMemberState **)field_menu_root->holder_24;
    state->field_14 = 0;
    state->field_18 = 1;
    panel_record_reset_to_lower(menu_screen_table.nodes_10[0x9B]->payload_24 + 8);
    panel_record_reset_to_lower(menu_screen_table.nodes_10[0x9C]->payload_24 + 8);
}

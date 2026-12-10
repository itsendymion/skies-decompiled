typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Entry {
    u8 unknown00[0x24];
    u8 *payload;
} Entry;

typedef struct Pages {
    u8 unknown00[0x10];
    Entry *entries[0xD4];
} Pages;

typedef struct Member {
    u8 unknown00[0x24];
    s32 slot;
} Member;

typedef struct Party {
    u8 unknown00[0x24];
    Member **members;
} Party;

typedef struct Config {
    u8 unknown00[0x7C];
    s32 slot;
} Config;

typedef struct CharacterRow {
    u8 unknown00[0x10];
    s16 stats[3];
    u8 unknown16[0x5C - 0x16];
} CharacterRow;

extern Pages menu_screen_table;
extern Config menu_page_records;
extern s8 game_progress[];
extern Party *field_menu_root;
extern const f32 lbl_8034AE94;
extern const f32 lbl_8034AE98;

extern void panel_record_set_target(u8 *record, f32 x, f32 y);
extern void panel_record_set_position(u8 *record, f32 x, f32 y);
extern void panel_record_reset_to_upper(u8 *record);
extern void field_menu_fill_stat_row(s8 kind, s16 value, s8 column);

void three_slot_page_setup_stat_column(void)
{
    Config *config = &menu_page_records;
    s32 slot;
    CharacterRow *row;
    s32 character;
    u8 *record;
    s32 i;
    s16 value;
    u8 kind;

    slot = field_menu_root->members[0]->slot;
    config->slot = slot;
    character = game_progress[0x328 + slot];
    record = menu_screen_table.entries[slot]->payload + 8;
    panel_record_set_target(record, lbl_8034AE94, lbl_8034AE98);
    panel_record_set_position(record, lbl_8034AE94, lbl_8034AE98);
    panel_record_reset_to_upper(record);
    row = (CharacterRow *)(game_progress + character * 0x5C);
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            value = row->stats[0];
            kind = 0;
            break;
        case 1:
            value = row->stats[1];
            kind = 1;
            break;
        case 2:
            value = row->stats[2];
            kind = 2;
            break;
        }
        field_menu_fill_stat_row(kind, value, i + 1);
    }
}

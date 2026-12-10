typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Payload {
    u8 unknown00[0xBC];
    void *node;
} Payload;

typedef struct Entry {
    u8 unknown00[0x24];
    u8 *payload;
} Entry;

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

/* Node table: a 0x10-byte header (four pointer slots) followed by the entries. */
extern Entry *menu_screen_table[];
extern Config menu_page_records;
extern s8 game_progress[];
extern Party *field_menu_root;
extern const f32 lbl_8034ADC0;
extern const f32 lbl_8034ADC4;

extern void character_screen_set_member_icon(s32 member, s8 slot);
extern void panel_record_set_target(u8 *record, f32 x, f32 y);
extern void panel_record_set_position(u8 *record, f32 x, f32 y);
extern void panel_record_reset_to_upper(u8 *record);
extern void status_panel_fill_member_record(void *node, s32 member, s8 column, s32 group, s32 mode);

/* Shows the member in the given party slot: selects it, places and refreshes the
   slot's node record, then fills the 15 column nodes (entries 0x23..0x31) as
   groups of 4, 5 and 6. */
static inline void showMember(Config *config, s32 slot)
{
    u8 *record;
    s32 i;
    s32 member;
    Entry **entry;

    member = game_progress[0x328 + slot];
    character_screen_set_member_icon(member, slot);
    record = menu_screen_table[config->slot + 4]->payload + 8;
    panel_record_set_target(record, lbl_8034ADC0, lbl_8034ADC4);
    panel_record_set_position(record, lbl_8034ADC0, lbl_8034ADC4);
    panel_record_reset_to_upper(record);
    entry = menu_screen_table;
    for (i = 0; i < 15; i++, entry++) {
        void *node = ((Payload *)entry[0x27]->payload)->node;
        if (i >= 0 && i < 4) {
            status_panel_fill_member_record(node, member, i, 0, 1);
        } else if (i >= 4 && i < 9) {
            status_panel_fill_member_record(node, member, i - 4, 1, 1);
        } else {
            status_panel_fill_member_record(node, member, i - 9, 2, 1);
        }
    }
}

void character_screen_show_member(void)
{
    Config *config = &menu_page_records;
    s32 slot;

    slot = field_menu_root->members[0]->slot;
    config->slot = slot;
    showMember(config, slot);
}

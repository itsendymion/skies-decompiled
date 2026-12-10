typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80180EA0Label {
    char *text_00;
    s32 value_04;
    char *text_08;
    s32 value_0C;
    u8 pad_10[4];
    u8 flag_14;
} Fn80180EA0Label;

typedef struct Fn80180EA0Payload {
    u8 pad_00[8];
    u8 record_08[0x6C];
    f32 value_74;
    u8 pad_78[0x44];
    void *descriptor_BC;
} Fn80180EA0Payload;

typedef struct Fn80180EA0Holder {
    u8 pad_00[0x24];
    Fn80180EA0Payload *payload_24;
} Fn80180EA0Holder;

typedef struct Fn80180EA0Global {
    u8 pad_00[0xC];
    s8 count_0C;
    u8 pad_0D[3];
    Fn80180EA0Holder *entries_10[0xA0];
} Fn80180EA0Global;

typedef struct Fn80180EA0Row {
    u8 pad_00[4];
    s32 value_04;
    u8 pad_08[0x70];
} Fn80180EA0Row;

typedef struct Fn80180EA0State {
    u8 pad_00[4];
    s32 field_04;
    u8 pad_08[0xC];
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    u8 pad_20[4];
    s32 field_24;
    s32 field_28;
    u32 field_2C;
    u8 pad_30[0x14];
    s32 field_44;
    u8 pad_48[4];
    s32 field_4C;
} Fn80180EA0State;

typedef struct Fn80180EA0Owner {
    u8 pad_00[0x24];
    Fn80180EA0State **slot_24;
} Fn80180EA0Owner;

typedef struct Fn80180EA0Query {
    u8 pad_00[4];
    s32 status_04;
    u8 pad_08[2];
    s8 byte_0A;
    s8 byte_0B;
    u8 pad_0C[0x7C];
} Fn80180EA0Query;

typedef struct Fn80180EA0Strings {
    char total[12];
    char left[20];
    char needed[16];
} Fn80180EA0Strings;

extern Fn80180EA0Row menu_page_records[];
extern Fn80180EA0Global menu_screen_table;
extern Fn80180EA0Owner *field_menu_root;
extern s8 game_progress[];

static char fn_80180EA0_total[] = "Moonberries";
static char fn_80180EA0_left[] = "Moonberries Left";
static char fn_80180EA0_needed[] = "Berries Needed";

extern void command_list_entry_init(void *descriptor, s8 byte_02, s8 byte_01, s8 byte_00, s8 variant);
extern void inventory_query_run(Fn80180EA0Query *query, s32 selector, s32 value, s32 flags, s32 mode);
extern void panel_record_reset_to_lower(void *record);
extern s32 moonberry_owned_count(void);

static inline void fn_80180EA0_rows(s32 selector)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        command_list_entry_init(menu_screen_table.entries_10[0x49 + i]->payload_24->descriptor_BC, selector, i, 2, 0);
    }
}

static inline void fn_80180EA0_labels(s8 *table, Fn80180EA0Row *config)
{
    Fn80180EA0Query query2;
    Fn80180EA0Query query1;
    Fn80180EA0Label *label;
    s32 needed;
    Fn80180EA0Label *other;

    label = menu_screen_table.entries_10[0x6A]->payload_24->descriptor_BC;
    label->text_00 = fn_80180EA0_total;
    label->text_08 = fn_80180EA0_needed;
    label->value_04 = (s8)moonberry_owned_count();
    inventory_query_run(&query1, (s8)table[config[1].value_04], 0, 0, 2);
    label->value_0C = query1.byte_0B;
    label->flag_14 = 0;

    other = menu_screen_table.entries_10[0x6B]->payload_24->descriptor_BC;
    other->text_00 = fn_80180EA0_left;
    other->text_08 = 0;
    inventory_query_run(&query2, (s8)table[config[1].value_04], 0, 0, 2);
    needed = query2.byte_0B;
    other->value_04 = (s8)moonberry_owned_count() - needed;
    other->value_0C = -1;
    other->flag_14 = 1;
}

void moonberry_screen_fill_list(void)
{
    Fn80180EA0Query query0;
    Fn80180EA0Row *config;
    s8 *table;
    s32 j;
    s32 active;
    Fn80180EA0State *state;
    s32 k;
    s32 d;
    u32 mask;
    s8 count;

    state = *field_menu_root->slot_24;
    config = menu_page_records;
    table = &game_progress[0x328];
    fn_80180EA0_rows(table[config[1].value_04]);

    fn_80180EA0_labels(table, config);

    {
        Fn80180EA0State *current = *field_menu_root->slot_24;
        current->field_14 = 0;
        current->field_18 = 1;
    }
    panel_record_reset_to_lower(menu_screen_table.entries_10[0x9B]->payload_24->record_08);
    panel_record_reset_to_lower(menu_screen_table.entries_10[0x9C]->payload_24->record_08);

    state->field_44 = 0;
    state->field_04 = 0;
    active = table[config[1].value_04];
    inventory_query_run(&query0, active, 0, state->field_44, 2);
    menu_screen_table.entries_10[0x49]->payload_24->value_74 = -4000.0f;
    menu_screen_table.entries_10[0x4A]->payload_24->value_74 = -4000.0f;
    menu_screen_table.entries_10[0x4B]->payload_24->value_74 = -4000.0f;
    menu_screen_table.entries_10[0x4C]->payload_24->value_74 = -4000.0f;
    menu_screen_table.entries_10[0x4D]->payload_24->value_74 = -4000.0f;
    menu_screen_table.entries_10[0x4E]->payload_24->value_74 = -4000.0f;
    for (j = 0; j < 6; j++) {
        inventory_query_run(&query0, active, j, 0, 2);
        if (query0.status_04 != -1) {
            state->field_44 = 0;
            break;
        }
    }
    menu_screen_table.entries_10[0x49]->payload_24->value_74 += 150.0f;
    menu_screen_table.entries_10[0x49]->payload_24->value_74 += 150.0f;
    state->field_4C = query0.byte_0A;

    mask = 0;
    for (k = 0; k < 6; k++) {
        inventory_query_run(&query0, active, k, 0, 2);
        if (query0.status_04 != -1) {
            mask |= 1 << k;
        }
    }
    state->field_1C = mask;
    state->field_24 = config[1].value_04;
    state->field_28 = config[1].value_04;
    state->field_2C = d = 0;
    count = menu_screen_table.count_0C;
    mask = 0;
    for (; d < count; d++) {
        mask |= 1 << d;
    }
    state->field_2C = mask;
}

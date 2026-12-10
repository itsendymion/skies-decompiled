typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80179554Node {
    u8 pad_00[0x24];
    u8 *payload_24;
} Fn80179554Node;

typedef struct Fn80179554State {
    u32 flags_00;
    u8 pad_04[0x10];
    u32 selected_14;
    u8 pad_18[4];
    u32 mask_1C;
    u32 field_20;
    u32 selected_24;
    u32 selected_28;
    u32 mask_2C;
    u8 pad_30[0x14];
    u32 query_value_44;
    u8 pad_48[4];
    int query_result_4C;
    u8 pad_50[0x1C];
    u32 mode_6C;
} Fn80179554State;

typedef struct Fn80179554Owner {
    u8 pad_00[0x24];
    Fn80179554State **records_24;
} Fn80179554Owner;

typedef struct Fn80179554Row {
    u8 state;
    s8 count;
    u8 unknown_02[2];
    short cost, id, value, priority;
    const void *entry;
    u32 metadata;
} Fn80179554Row;

typedef struct Fn80179554Query {
    int field_00;
    int result_04;
    u8 field_08;
    u8 field_09;
    s8 result_0A;
    u8 unknown_0B[5];
    Fn80179554Row rows[6];
} Fn80179554Query;

typedef struct Fn80179554Record {
    u8 pad_00[0x74];
    float field_74;
} Fn80179554Record;

typedef struct Fn80179554Config {
    u8 pad_00[0x7C];
    u32 index_7C;
} Fn80179554Config;

typedef struct Fn80179554Global {
    u8 pad_00[0x0C];
    s8 member_count_0C;
    u8 pad_0D[3];
    Fn80179554Node *entries[0x41];
} Fn80179554Global;

extern Fn80179554Global menu_screen_table;
extern s8 game_progress[];
extern Fn80179554Config menu_page_records;
extern Fn80179554Owner *field_menu_root;

extern const float lbl_8034AFCC;
extern const float lbl_8034AFB0;

extern void inventory_query_run(Fn80179554Query *entry, s8 selector, int value,
                        int flags, int mode);

extern int party_member_knows_any_spell(int selector);

void command_column_reset_for_member(void)
{
    Fn80179554Config *config;
    Fn80179554Node **entries;
    int i;
    Fn80179554Query query;
    int j;
    int index;
    u32 mask;
    int selector;
    Fn80179554State *state;
    config = &menu_page_records;

    state = field_menu_root->records_24[0];
    state->selected_14 = 0;
    state->mask_1C = 0;
    state->query_value_44 = 0;

    selector = game_progress[config->index_7C + 0x328];

    inventory_query_run(&query, selector, state->selected_14,
                state->query_value_44, 1);

    entries = menu_screen_table.entries;
    ((Fn80179554Record *)entries[0x3B]->payload_24)->field_74 = lbl_8034AFCC;
    ((Fn80179554Record *)entries[0x3C]->payload_24)->field_74 = lbl_8034AFCC;
    ((Fn80179554Record *)entries[0x3D]->payload_24)->field_74 = lbl_8034AFCC;
    ((Fn80179554Record *)entries[0x3E]->payload_24)->field_74 = lbl_8034AFCC;
    ((Fn80179554Record *)entries[0x3F]->payload_24)->field_74 = lbl_8034AFCC;
    ((Fn80179554Record *)entries[0x40]->payload_24)->field_74 = lbl_8034AFCC;

    for (i = 0; i < 6; i++) {
        inventory_query_run(&query, selector, i, 0, 1);
        if (query.result_04 != -1) {
            state->selected_14 = i;
            state->query_value_44 = 0;
            break;
        }
    }

    mask = 0;
    index = state->selected_14 + 0x3B;
    ((Fn80179554Record *)entries[index]->payload_24)->field_74 += lbl_8034AFB0;
    ((Fn80179554Record *)entries[index]->payload_24)->field_74 += lbl_8034AFB0;
    state->query_result_4C = query.result_0A;

    for (j = 0; j < 6; j++) {
        inventory_query_run(&query, selector, j, 0, 1);
        if (query.result_04 != -1) {
            mask |= 1u << j;
        }
    }

    state->mask_1C = mask;
    state->selected_24 = config->index_7C;
    state->selected_28 = config->index_7C;
    state->mask_2C = 0;
    /* retail builds the member mask in the entry-index local */
    index = 0;
    for (j = 0; j < menu_screen_table.member_count_0C; j++) {
        if (party_member_knows_any_spell(game_progress[0x328 + j]) != 0) index |= 1u << j;
    }
    state->mask_2C = index;
}

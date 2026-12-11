typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandColumnResetForMemberNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CommandColumnResetForMemberNode;

typedef struct CommandColumnResetForMemberState {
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
} CommandColumnResetForMemberState;

typedef struct CommandColumnResetForMemberOwner {
    u8 pad_00[0x24];
    CommandColumnResetForMemberState **records_24;
} CommandColumnResetForMemberOwner;

typedef struct CommandColumnResetForMemberRow {
    u8 state;
    s8 count;
    u8 unknown_02[2];
    short cost, id, value, priority;
    const void *entry;
    u32 metadata;
} CommandColumnResetForMemberRow;

typedef struct CommandColumnResetForMemberQuery {
    int field_00;
    int result_04;
    u8 field_08;
    u8 field_09;
    s8 result_0A;
    u8 unknown_0B[5];
    CommandColumnResetForMemberRow rows[6];
} CommandColumnResetForMemberQuery;

typedef struct CommandColumnResetForMemberRecord {
    u8 pad_00[0x74];
    float field_74;
} CommandColumnResetForMemberRecord;

typedef struct CommandColumnResetForMemberConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
} CommandColumnResetForMemberConfig;

typedef struct CommandColumnResetForMemberGlobal {
    u8 pad_00[0x0C];
    s8 member_count_0C;
    u8 pad_0D[3];
    CommandColumnResetForMemberNode *entries[0x41];
} CommandColumnResetForMemberGlobal;

extern CommandColumnResetForMemberGlobal menu_screen_table;
extern s8 game_progress[];
extern CommandColumnResetForMemberConfig menu_page_records;
extern CommandColumnResetForMemberOwner *field_menu_root;

extern const float lbl_8034AFCC;
extern const float lbl_8034AFB0;

extern void inventory_query_run(CommandColumnResetForMemberQuery *entry, s8 selector, int value,
                        int flags, int mode);

extern int party_member_knows_any_spell(int selector);

void command_column_reset_for_member(void)
{
    CommandColumnResetForMemberConfig *config;
    CommandColumnResetForMemberNode **entries;
    int i;
    CommandColumnResetForMemberQuery query;
    int j;
    int index;
    u32 mask;
    int selector;
    CommandColumnResetForMemberState *state;
    config = &menu_page_records;

    state = field_menu_root->records_24[0];
    state->selected_14 = 0;
    state->mask_1C = 0;
    state->query_value_44 = 0;

    selector = game_progress[config->index_7C + 0x328];

    inventory_query_run(&query, selector, state->selected_14,
                state->query_value_44, 1);

    entries = menu_screen_table.entries;
    ((CommandColumnResetForMemberRecord *)entries[0x3B]->payload_24)->field_74 = lbl_8034AFCC;
    ((CommandColumnResetForMemberRecord *)entries[0x3C]->payload_24)->field_74 = lbl_8034AFCC;
    ((CommandColumnResetForMemberRecord *)entries[0x3D]->payload_24)->field_74 = lbl_8034AFCC;
    ((CommandColumnResetForMemberRecord *)entries[0x3E]->payload_24)->field_74 = lbl_8034AFCC;
    ((CommandColumnResetForMemberRecord *)entries[0x3F]->payload_24)->field_74 = lbl_8034AFCC;
    ((CommandColumnResetForMemberRecord *)entries[0x40]->payload_24)->field_74 = lbl_8034AFCC;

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
    ((CommandColumnResetForMemberRecord *)entries[index]->payload_24)->field_74 += lbl_8034AFB0;
    ((CommandColumnResetForMemberRecord *)entries[index]->payload_24)->field_74 += lbl_8034AFB0;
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

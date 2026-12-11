typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionEditorSetupOptionStateNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} SelectionEditorSetupOptionStateNode;

typedef struct SelectionEditorSetupOptionStateState {
    u32 flags_00;
    u8 pad_04[0x10];
    u32 selected_14;
    u8 pad_18[4];
    u32 mask_1C;
    u8 pad_20[0x24];
    u32 query_value_44;
    u8 pad_48[4];
    int query_result_4C;
    u8 pad_50[0x1C];
    u32 mode_6C;
} SelectionEditorSetupOptionStateState;

typedef struct SelectionEditorSetupOptionStateOwner {
    u8 pad_00[0x24];
    SelectionEditorSetupOptionStateState **records_24;
} SelectionEditorSetupOptionStateOwner;

typedef struct SelectionEditorSetupOptionStateQuery {
    int field_00;
    int result_04;
    u8 field_08;
    u8 field_09;
    s8 result_0A;
    u8 field_0B;
    u8 mode0_output[0x80];
} SelectionEditorSetupOptionStateQuery;

typedef struct SelectionEditorSetupOptionStateRecord {
    u8 pad_00[0x74];
    float field_74;
} SelectionEditorSetupOptionStateRecord;

typedef struct SelectionEditorSetupOptionStateConfig {
    u8 pad_00[0x7C];
    u32 index_7C;
} SelectionEditorSetupOptionStateConfig;

typedef struct SelectionEditorSetupOptionStateGlobal {
    u8 pad_00[0x10];
    SelectionEditorSetupOptionStateNode *entries[0x3A];
} SelectionEditorSetupOptionStateGlobal;

extern SelectionEditorSetupOptionStateGlobal menu_screen_table;
extern s8 game_progress[];
extern SelectionEditorSetupOptionStateConfig menu_page_records;
extern SelectionEditorSetupOptionStateOwner *field_menu_root;

extern const float lbl_8034AF74;
extern const float lbl_8034AF58;

extern void inventory_query_run(SelectionEditorSetupOptionStateQuery *entry, s8 selector, int value,
                        int flags, int mode);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                       s8 arg5);
extern void field_menu_set_help_text(void *value);

void selection_editor_setup_option_state(void)
{
    SelectionEditorSetupOptionStateNode **entries;
    int i;
    int selector;
    SelectionEditorSetupOptionStateState *state;
    SelectionEditorSetupOptionStateQuery query;
    int j;
    int index;
    u32 mask;

    state = field_menu_root->records_24[0];
    state->selected_14 = 0;
    state->mask_1C = 0;
    state->query_value_44 = 0;

    selector = game_progress[menu_page_records.index_7C + 0x328];

    inventory_query_run(&query, selector, state->selected_14,
                state->query_value_44, 0);

    entries = menu_screen_table.entries;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x34]->payload_24)->field_74 = lbl_8034AF74;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x35]->payload_24)->field_74 = lbl_8034AF74;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x36]->payload_24)->field_74 = lbl_8034AF74;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x37]->payload_24)->field_74 = lbl_8034AF74;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x38]->payload_24)->field_74 = lbl_8034AF74;
    ((SelectionEditorSetupOptionStateRecord *)entries[0x39]->payload_24)->field_74 = lbl_8034AF74;

    for (i = 0; i < 6; i++) {
        inventory_query_run(&query, selector, i, 0, 0);
        if (query.result_04 != -1) {
            state->selected_14 = i;
            state->query_value_44 = 0;
            break;
        }
    }

    mask = 0;
    index = state->selected_14 + 0x34;
    ((SelectionEditorSetupOptionStateRecord *)entries[index]->payload_24)->field_74 += lbl_8034AF58;
    ((SelectionEditorSetupOptionStateRecord *)entries[index]->payload_24)->field_74 += lbl_8034AF58;
    state->query_result_4C = query.result_0A;

    for (j = 0; j < 6; j++) {
        inventory_query_run(&query, selector, j, 0, 0);
        if (query.result_04 != -1) {
            mask |= 1u << j;
        }
    }

    state->mask_1C = mask;
    state->mode_6C = 0;
    menu_record_set_five_flags(&state->flags_00, 0, 1, 0, 0, 0);
    field_menu_set_help_text(0);
}

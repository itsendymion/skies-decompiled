typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ItemUseScreenResetSelectionNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} ItemUseScreenResetSelectionNode;

typedef struct ItemUseScreenResetSelectionState {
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
} ItemUseScreenResetSelectionState;

typedef struct ItemUseScreenResetSelectionQuery {
    int field_00;
    int result_04;
    u8 field_08;
    u8 field_09;
    s8 result_0A;
    u8 field_0B;
    u8 mode0_output[0x80];
} ItemUseScreenResetSelectionQuery;

typedef struct ItemUseScreenResetSelectionRecord {
    u8 pad_00[0x74];
    float field_74;
} ItemUseScreenResetSelectionRecord;

typedef struct ItemUseScreenResetSelectionConfig {
    u8 pad_000[0x7C];
    u32 index_07C;
    u8 pad_080[0x2C8];
    ItemUseScreenResetSelectionState state_348;
} ItemUseScreenResetSelectionConfig;

typedef struct ItemUseScreenResetSelectionGlobal {
    u8 pad_00[0x10];
    ItemUseScreenResetSelectionNode *entries[0x3A];
} ItemUseScreenResetSelectionGlobal;

extern ItemUseScreenResetSelectionGlobal menu_screen_table;
extern s8 game_progress[];
extern ItemUseScreenResetSelectionConfig menu_page_records;

extern const float lbl_8034B1C8;
extern const float lbl_8034B1CC;

extern void inventory_query_run(ItemUseScreenResetSelectionQuery *entry, s8 selector, int value,
                        int flags, int mode);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                       s8 arg5);
extern void field_menu_set_help_text(void *value);

void item_use_screen_reset_selection(void)
{
    ItemUseScreenResetSelectionNode **entries;
    int i;
    int selector;
    ItemUseScreenResetSelectionState *state;
    ItemUseScreenResetSelectionQuery query;
    int j;
    int index;
    u32 mask;

    state = &menu_page_records.state_348;
    state->selected_14 = 0;
    state->mask_1C = 0;
    state->query_value_44 = 0;

    selector = game_progress[menu_page_records.index_07C + 0x328];

    inventory_query_run(&query, selector, 0, 0, 0);

    entries = menu_screen_table.entries;
    ((ItemUseScreenResetSelectionRecord *)entries[0x34]->payload_24)->field_74 = lbl_8034B1C8;
    ((ItemUseScreenResetSelectionRecord *)entries[0x35]->payload_24)->field_74 = lbl_8034B1C8;
    ((ItemUseScreenResetSelectionRecord *)entries[0x36]->payload_24)->field_74 = lbl_8034B1C8;
    ((ItemUseScreenResetSelectionRecord *)entries[0x37]->payload_24)->field_74 = lbl_8034B1C8;
    ((ItemUseScreenResetSelectionRecord *)entries[0x38]->payload_24)->field_74 = lbl_8034B1C8;
    ((ItemUseScreenResetSelectionRecord *)entries[0x39]->payload_24)->field_74 = lbl_8034B1C8;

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
    ((ItemUseScreenResetSelectionRecord *)entries[index]->payload_24)->field_74 += lbl_8034B1CC;
    ((ItemUseScreenResetSelectionRecord *)entries[index]->payload_24)->field_74 += lbl_8034B1CC;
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

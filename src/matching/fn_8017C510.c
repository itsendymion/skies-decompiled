typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct EquipmentPageSetupComparePayload {
    u32 enabled_00;
    u8 pad_04[4];
    u8 record_08[1];
} EquipmentPageSetupComparePayload;

typedef struct EquipmentPageSetupCompareNode {
    u8 pad_00[0x24];
    EquipmentPageSetupComparePayload *payload_24;
} EquipmentPageSetupCompareNode;

typedef struct EquipmentPageSetupCompareState {
    u8 pad_00[0x24];
    u32 value_24;
    u8 pad_28[0x1C];
    u32 page_44;
} EquipmentPageSetupCompareState;

typedef struct EquipmentPageSetupCompareOwner {
    u8 pad_00[0x24];
    EquipmentPageSetupCompareState **records_24;
} EquipmentPageSetupCompareOwner;

typedef struct EquipmentPageSetupCompareConfig {
    u8 pad_000[0x1E4];
    u32 slot_1E4;
    u8 pad_1E8[0x1C];
    u32 value_204;
    u8 pad_208[0x324];
    u32 member_52C;
    u8 pad_530[0x1C];
    u32 category_54C;
} EquipmentPageSetupCompareConfig;

/* Node table: a 0x10-byte header (four pointer slots) followed by the entries. */
extern EquipmentPageSetupCompareNode *menu_screen_table[];
/* Menu configuration block, viewed through EquipmentPageSetupCompareConfig. */
extern u8 menu_page_records[];
extern EquipmentPageSetupCompareOwner *field_menu_root;
extern const f32 lbl_8034B068;

extern void field_menu_release_node_boxes_and_modes(void);
extern int inventory_query_row_count(s8 selector, s8 row, int mode, s8 column);
extern void panel_record_set_dimming(void *record, u8 value);
extern void panel_record_set_brightness(void *record, f32 value);

/* Page setup (sibling of transition_screen_show_records): shows the page nodes (entry 8, the
   configured slot's node 0x7C + slot, 0x74..0x79), copies the configured value
   into the menu state and hides 0x75/0x77 when inventory_query_row_count reports nothing
   for the member/category/page; then hides and resets the seven records of
   entries 0x53..0x59 and shows 0x53, 0x58 and 0x64, hiding 0x69. */
void equipment_page_setup_compare(void)
{
    EquipmentPageSetupCompareConfig *config;
    EquipmentPageSetupCompareState *state;
    int i;
    u8 *record;

    config = (EquipmentPageSetupCompareConfig *)menu_page_records;
    state = field_menu_root->records_24[0];
    field_menu_release_node_boxes_and_modes();

    menu_screen_table[8]->payload_24->enabled_00 = 1;
    menu_screen_table[0x7C + config->slot_1E4]->payload_24->enabled_00 = 1;
    menu_screen_table[0x74]->payload_24->enabled_00 = 1;
    menu_screen_table[0x75]->payload_24->enabled_00 = 1;
    menu_screen_table[0x78]->payload_24->enabled_00 = 1;
    menu_screen_table[0x76]->payload_24->enabled_00 = 1;
    menu_screen_table[0x77]->payload_24->enabled_00 = 1;
    menu_screen_table[0x79]->payload_24->enabled_00 = 1;

    state->value_24 = config->value_204;
    if (inventory_query_row_count((s8)config->member_52C, (s8)(config->category_54C + 6), 4,
                    (s8)state->page_44) <= 0) {
        menu_screen_table[0x75]->payload_24->enabled_00 = 0;
        menu_screen_table[0x77]->payload_24->enabled_00 = 0;
    }

    for (i = 0; i < 7; i++) {
        menu_screen_table[0x53 + i]->payload_24->enabled_00 = 0;
        record = menu_screen_table[0x53 + i]->payload_24->record_08;
        panel_record_set_dimming(record, 0);
        panel_record_set_brightness(record, lbl_8034B068);
    }

    menu_screen_table[0x53]->payload_24->enabled_00 = 1;
    menu_screen_table[0x58]->payload_24->enabled_00 = 1;
    menu_screen_table[0x64]->payload_24->enabled_00 = 1;
    menu_screen_table[0x69]->payload_24->enabled_00 = 0;
}

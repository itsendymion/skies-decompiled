typedef struct SearchSlotScreenPlaceWindowsNode {
    unsigned char pad_00[0x24];
    unsigned char *payload_24;
} SearchSlotScreenPlaceWindowsNode;

extern SearchSlotScreenPlaceWindowsNode *menu_screen_table[];

extern int field_menu_list_node_87_or_88(void);
extern int field_menu_list_node_8d_or_8f(void);
extern void panel_record_set_target(float *payload, float arg1, float arg2);
extern void panel_record_set_position(float *payload, float arg1, float arg2);
extern const float lbl_8034AE4C;
extern const float lbl_8034AE50;
extern const float lbl_8034AE68;
extern const float lbl_8034AE70;
extern const float lbl_8034AE74;
extern const float lbl_8034AE78;

void search_slot_screen_place_windows(void)
{
    SearchSlotScreenPlaceWindowsNode *node;
    float *payload;

    node = menu_screen_table[field_menu_list_node_87_or_88() + 4];
    payload = (float *)(node->payload_24 + 8);
    panel_record_set_target(payload, lbl_8034AE4C, lbl_8034AE70);
    panel_record_set_position(payload, lbl_8034AE4C, lbl_8034AE70);

    node = menu_screen_table[field_menu_list_node_8d_or_8f() + 4];
    payload = (float *)(node->payload_24 + 8);
    panel_record_set_target(payload, lbl_8034AE68, lbl_8034AE50);
    panel_record_set_position(payload, lbl_8034AE68, lbl_8034AE50);

    node = menu_screen_table[0x6B];
    payload = (float *)(node->payload_24 + 8);
    panel_record_set_target(payload, lbl_8034AE74, lbl_8034AE78);
    panel_record_set_position(payload, lbl_8034AE74, lbl_8034AE78);
}

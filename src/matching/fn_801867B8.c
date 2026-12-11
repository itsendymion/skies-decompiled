typedef unsigned char u8;
typedef signed int s32;

typedef struct ItemPanelRunType66NodeNode {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *payload24;
} ItemPanelRunType66NodeNode;

typedef struct ItemPanelRunType66NodePayload {
    s32 mode;
    s32 type;
    char pad08[0x84];
    float value8C;
} ItemPanelRunType66NodePayload;

extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern const float lbl_8034B288;
extern const double lbl_8034B290;

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void node_panel_record_step(void *payload);
extern void menu_node_free_record(void *payload);
extern void panel_record_update_corners(void *payload);
extern void field_menu_node_queue(const void *payload);

void item_panel_run_type_66_node(ItemPanelRunType66NodeNode *arg0) {
    float *record = (float *)((char *)arg0->payload24 + 8);
    s32 index;
    float value;

    switch (((ItemPanelRunType66NodePayload *)arg0->payload24)->type) {
    case 0x66:
        index = *(s32 *)(menu_page_records + 0x61C);
    }

    value = (float)(index * 0x18 + 0x7C);
    panel_record_set_target(record, lbl_8034B288, value);
    panel_record_set_position(record, lbl_8034B288, value);

    switch (arg0->state19) {
    case 0:
    case 0xFE:
        arg0->state19 = 1;
    case 1:
        node_panel_record_step(record);
        panel_record_update_corners(record);
        if (((ItemPanelRunType66NodePayload *)arg0->payload24)->mode == 1) {
            u8 *shared = *(u8 **)(field_menu_root + 0x24);
            float sharedValue = *(float *)(*(u8 **)shared + 0x74);

            ((ItemPanelRunType66NodePayload *)arg0->payload24)->value8C = sharedValue;
            field_menu_node_queue(arg0->payload24);
        }
        break;
    case 0x64:
        arg0->state19 = 0xFF;
        break;
    case 0xFF:
        menu_node_free_record(arg0->payload24);
        arg0->flags18 |= 0x40;
        break;
    }
}

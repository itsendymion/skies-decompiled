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

extern void panel_record_set_target(float *record, float arg1, float arg2);
extern void panel_record_set_position(float *record, float arg1, float arg2);
extern void node_panel_record_step(void *payload);
extern void menu_node_free_record(void *payload);
extern void panel_record_update_corners(void *payload);
extern void field_menu_node_queue(const void *payload);

void status_panel_list_cursor_callback(ItemPanelRunType66NodeNode *arg0) {
    float *record = (float *)((char *)arg0->payload24 + 8);
    s32 index;
    signed short row_offset, column_x;
    float x, y;

    /* Registration selects this callback only for payload type 0x67. */
    switch (((ItemPanelRunType66NodePayload *)arg0->payload24)->type) {
    case 0x67:
        if (*(s32 *)(menu_page_records + 0x70C) == 0) {
            row_offset = 0x18;
            index = *(s32 *)(menu_page_records + 0x784);
            column_x = (signed short)((*(s32 *)(menu_page_records + 0x7C4) % 2) * 0xF8);
        } else {
            row_offset = 0;
            index = *(s32 *)(menu_page_records + 0x784);
            column_x = (signed short)((*(s32 *)(menu_page_records + 0x7C4) % 2) * 0xF8);
        }
    }
    x = (float)(column_x + 0x30);
    y = (float)(index * 0x18 + 0x83 + row_offset);
    panel_record_set_target(record, x, y);
    panel_record_set_position(record, x, y);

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

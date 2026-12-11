typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct CommandRowListCursorCallbackNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    u8 *payload_24;
} CommandRowListCursorCallbackNode;

extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern const f32 lbl_8034B308;

extern void panel_record_set_target(f32 *record, f32 arg1, f32 arg2);
extern void panel_record_set_position(f32 *record, f32 arg1, f32 arg2);
extern void node_panel_record_step(void *payload);
extern void panel_record_update_corners(void *payload);
extern void menu_node_free_record(void *payload);
extern void field_menu_node_queue(const void *payload);

void command_row_list_cursor_callback(CommandRowListCursorCallbackNode *arg0) {
    CommandRowListCursorCallbackNode *self = arg0;
    u8 *record = self->payload_24 + 8;
    f32 value;
    s32 index;

    switch (*(s32 *)(self->payload_24 + 4)) {
    case 0x61:
        index = *(s32 *)(menu_page_records + 0x34C);
        break;
    case 0x62:
        index = *(s32 *)(menu_page_records + 0x25C);
        break;
    case 0x63:
        index = *(s32 *)(menu_page_records + 0x43C);
        break;
    case 0x64:
        index = *(s32 *)(menu_page_records + 0x4B4);
        break;
    case 0x65:
        index = *(s32 *)(menu_page_records + 0x5A4);
        break;
    }

    value = (f32)(index * 0x18 + 0xCC);
    panel_record_set_target((f32 *)record, lbl_8034B308, value);
    panel_record_set_position((f32 *)record, lbl_8034B308, value);

    switch (self->state_19) {
    case 0:
    case 0xFE:
        self->state_19 = 1;
    case 1:
        node_panel_record_step(record);
        panel_record_update_corners(record);
        if (*(s32 *)self->payload_24 == 1) {
            u8 *owner = *(u8 **)(field_menu_root + 0x24);
            u8 *record = *(u8 **)(owner + 0x00);
            *(f32 *)(self->payload_24 + 0x8C) = *(f32 *)(record + 0x74);
            field_menu_node_queue(self->payload_24);
        }
        break;
    case 0x64:
        self->state_19 = 0xFF;
        break;
    case 0xFF:
        menu_node_free_record(self->payload_24);
        self->flags_18 |= 0x40;
        break;
    }
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct StatusPanelNodeTaskSub {
    s8 mode;
} StatusPanelNodeTaskSub;

typedef struct StatusPanelNodeTaskPayload {
    s32 mode;
    char pad4[0xB8];
    StatusPanelNodeTaskSub *subBC;
} StatusPanelNodeTaskPayload;

typedef struct StatusPanelNodeTaskNode {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    StatusPanelNodeTaskPayload *payload24;
} StatusPanelNodeTaskNode;

extern s32 reset_in_progress;

extern void node_panel_record_step(void *arg0);
extern void panel_record_update_corners(void *arg0);
extern void render_set_depth_test(s32 arg0, s32 arg1, s32 arg2);
extern void menu_node_draw_sprite_layers(StatusPanelNodeTaskPayload *arg0);
extern void status_panel_detail(StatusPanelNodeTaskPayload *arg0);
extern void status_panel_text_page(StatusPanelNodeTaskPayload *arg0);
extern void status_panel_seven_slot_values(StatusPanelNodeTaskPayload *arg0);
extern void field_menu_draw_selection_marker(StatusPanelNodeTaskPayload *arg0);
extern void menu_node_free_record(StatusPanelNodeTaskPayload *arg0);

/*
 * Task callback of the status-screen panel nodes: steps the payload,
 * draws the menu text page and the kind-specific panel while visible, and
 * releases the payload in state 0xFF.
 */
void status_panel_node_task(StatusPanelNodeTaskNode *arg0) {
    StatusPanelNodeTaskNode *self = arg0;
    StatusPanelNodeTaskPayload *payload = self->payload24;
    void *payload8 = (void *)((char *)payload + 8);
    StatusPanelNodeTaskSub *sub = payload->subBC;

    switch (self->state19) {
    case 0:
    case 0xfe:
        self->state19 = 1;
    case 1:
        /* Global leave flag: close after this frame. */
        if (reset_in_progress != 0) {
            self->state19 = 0xff;
        }
        node_panel_record_step(payload8);
        panel_record_update_corners(payload8);
        /* Payload word 0 is the visible flag. */
        if (self->payload24->mode == 1) {
            render_set_depth_test(0, 3, 0);
            menu_node_draw_sprite_layers(self->payload24);
            render_set_depth_test(1, 3, 1);
            /* Record kind: 1 detail, 0 status text, 2 seven-slot values, 3 values + effect. */
            switch (sub->mode) {
            case 1:
                status_panel_detail(self->payload24);
                break;
            case 0:
                status_panel_text_page(self->payload24);
                break;
            case 2:
                status_panel_seven_slot_values(self->payload24);
                break;
            case 3:
                status_panel_seven_slot_values(self->payload24);
                field_menu_draw_selection_marker(self->payload24);
                break;
            }
        }
        break;
    case 0x64:
        self->state19 = 0xff;
        break;
    case 0xff:
        menu_node_free_record(payload);
        /* Flag 0x40: delete the task. */
        self->flags18 |= 0x40;
        break;
    }
}

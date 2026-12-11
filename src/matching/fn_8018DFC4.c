typedef unsigned char u8;

typedef struct {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *unk24;
} PanelLabelNodeRunNode;

typedef struct {
    int mode;
    char pad4[0x14];
    u8 flags18;
    u8 state19;
} PanelLabelNodeRunPayload;

extern int reset_in_progress;

extern void node_panel_record_step(PanelLabelNodeRunPayload *arg0);
extern void panel_record_update_corners(PanelLabelNodeRunPayload *arg0);
extern void menu_node_draw_object_marker(PanelLabelNodeRunPayload *payload);
extern void panel_label_draw(PanelLabelNodeRunPayload *arg0);
extern void menu_node_free_record(PanelLabelNodeRunPayload *arg0);

void panel_label_node_run(PanelLabelNodeRunNode *arg0) {
    PanelLabelNodeRunNode *self = arg0;
    PanelLabelNodeRunPayload *payload8 = (PanelLabelNodeRunPayload *)((char *)self->unk24 + 8);

    if (reset_in_progress != 0) {
        self->state19 = 0xff;
    }

    switch (self->state19) {
    case 0:
    case 0xfe:
        self->state19 = 1;
    case 1:
        node_panel_record_step(payload8);
        panel_record_update_corners(payload8);
        if (((PanelLabelNodeRunPayload *)self->unk24)->mode == 1) {
            menu_node_draw_object_marker(self->unk24);
            panel_label_draw(self->unk24);
        }
        break;
    case 0x64:
        self->state19 = 0xff;
        break;
    case 0xff:
        menu_node_free_record(self->unk24);
        self->flags18 |= 0x40;
        break;
    }
}

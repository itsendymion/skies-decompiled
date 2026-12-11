typedef unsigned char u8;

typedef struct {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *unk24;
} SequencePanelGaugeNodeTaskNode;

typedef struct {
    int mode;
    char pad4[0x14];
    u8 flags18;
    u8 state19;
} SequencePanelGaugeNodeTaskPayload;

extern int reset_in_progress;

extern void node_panel_record_step(SequencePanelGaugeNodeTaskPayload *arg0);
extern void panel_record_update_corners(SequencePanelGaugeNodeTaskPayload *arg0);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void sequence_panel_draw_gauge(SequencePanelGaugeNodeTaskPayload *arg0);
extern void menu_node_free_record(SequencePanelGaugeNodeTaskPayload *arg0);

void sequence_panel_gauge_node_task(SequencePanelGaugeNodeTaskNode *arg0) {
    SequencePanelGaugeNodeTaskNode *self = arg0;
    SequencePanelGaugeNodeTaskPayload *payload8 = (SequencePanelGaugeNodeTaskPayload *)((char *)self->unk24 + 8);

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
        if (((SequencePanelGaugeNodeTaskPayload *)self->unk24)->mode == 1) {
            menu_node_draw_sprite_layers(self->unk24);
            sequence_panel_draw_gauge(self->unk24);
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

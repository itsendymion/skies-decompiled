typedef unsigned char u8;

typedef struct ItemPanelRunNodeNode {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *unk24;
} ItemPanelRunNodeNode;

typedef struct ItemPanelRunNodeChild {
    char state0;
    signed char state1;
} ItemPanelRunNodeChild;

typedef struct ItemPanelRunNodePayload {
    int mode;
    char pad4[0xB8];
    ItemPanelRunNodeChild *childBC;
} ItemPanelRunNodePayload;

extern int reset_in_progress;

extern void node_panel_record_step(ItemPanelRunNodePayload *arg0);
extern void panel_record_update_corners(ItemPanelRunNodePayload *arg0);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void command_row_draw_member_icons(ItemPanelRunNodePayload *arg0);
extern void item_panel_draw(ItemPanelRunNodePayload *arg0);
extern void menu_node_free_record(ItemPanelRunNodePayload *arg0);

void item_panel_run_node(ItemPanelRunNodeNode *arg0) {
    ItemPanelRunNodeNode *self = arg0;
    ItemPanelRunNodePayload *payload8 =
        (ItemPanelRunNodePayload *)((char *)self->unk24 + 8);
    ItemPanelRunNodeChild *child =
        ((ItemPanelRunNodePayload *)self->unk24)->childBC;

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
        if (((ItemPanelRunNodePayload *)self->unk24)->mode == 1) {
            menu_node_draw_sprite_layers(self->unk24);
            switch (child->state1) {
            case 4:
                command_row_draw_member_icons(self->unk24);
                break;
            default:
                item_panel_draw(self->unk24);
                break;
            }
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

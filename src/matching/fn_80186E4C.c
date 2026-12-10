typedef unsigned char u8;

typedef struct Fn80186E4CNode {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *unk24;
} Fn80186E4CNode;

typedef struct Fn80186E4CChild {
    char state0;
    signed char state1;
} Fn80186E4CChild;

typedef struct Fn80186E4CPayload {
    int mode;
    char pad4[0xB8];
    Fn80186E4CChild *childBC;
} Fn80186E4CPayload;

extern int reset_in_progress;

extern void node_panel_record_step(Fn80186E4CPayload *arg0);
extern void panel_record_update_corners(Fn80186E4CPayload *arg0);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void command_row_draw_member_icons(Fn80186E4CPayload *arg0);
extern void item_panel_draw(Fn80186E4CPayload *arg0);
extern void menu_node_free_record(Fn80186E4CPayload *arg0);

void item_panel_run_node(Fn80186E4CNode *arg0) {
    Fn80186E4CNode *self = arg0;
    Fn80186E4CPayload *payload8 =
        (Fn80186E4CPayload *)((char *)self->unk24 + 8);
    Fn80186E4CChild *child =
        ((Fn80186E4CPayload *)self->unk24)->childBC;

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
        if (((Fn80186E4CPayload *)self->unk24)->mode == 1) {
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

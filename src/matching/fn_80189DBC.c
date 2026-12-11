typedef unsigned char u8;

typedef struct {
    char pad0[0x18];
    u8 flags18;
    u8 state19;
    char pad1A[0xA];
    void *unk24;
} OptionRowNodeTaskNode;

typedef struct {
    int mode;
    char pad4[0x14];
    u8 flags18;
    u8 state19;
} OptionRowNodeTaskPayload;

extern int reset_in_progress;

extern void node_panel_record_step(OptionRowNodeTaskPayload *arg0);
extern void panel_record_update_corners(OptionRowNodeTaskPayload *arg0);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void option_row_draw(OptionRowNodeTaskPayload *arg0);
extern void menu_node_free_record(OptionRowNodeTaskPayload *arg0);

void option_row_node_task(OptionRowNodeTaskNode *arg0) {
    OptionRowNodeTaskNode *self = arg0;
    OptionRowNodeTaskPayload *payload8 = (OptionRowNodeTaskPayload *)((char *)self->unk24 + 8);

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
        if (((OptionRowNodeTaskPayload *)self->unk24)->mode == 1) {
            menu_node_draw_sprite_layers(self->unk24);
            option_row_draw(self->unk24);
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

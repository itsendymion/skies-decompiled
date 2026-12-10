typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Node {
    u8 pad_00[0x14];
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *payload_24;
} Node;

typedef struct Child {
    s32 pad_00;
    void *text_04;
    u8 pad_08[0x10];
    s32 mode_18;
} Child;

typedef struct Payload {
    s32 mode_00;
    u8 pad_04[0x28];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 offset_74;
    u8 pad_78[0x44];
    Child *child_BC;
} Payload;

extern s32 reset_in_progress;
extern const f32 lbl_8034ACA0;
extern void node_panel_record_step(Payload *payload);
extern void panel_record_update_corners(Payload *payload);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_queue_at_position(s16 x, s16 y, void *text);
extern void text_colour_stack_pop(s32 amount);
extern void menu_node_free_record(void *payload);

extern void label_node_draw_two_line_entry(void *);
extern void label_node_draw_selection_row(void *);
extern void label_node_draw_cupil_entry(void *);
extern void *party_current_title_name(void);

void label_node_callback(Node *arg0) {
    f32 saved;
    s16 y;
    s16 x;
    Payload *payload;
    Node *self = arg0;
    Payload *payload8 = (Payload *)((char *)self->payload_24 + 8);
    Child *child = ((Payload *)self->payload_24)->child_BC;


    if (reset_in_progress != 0) {
        self->state_19 = 0xff;
    }

    switch (self->state_19) {
    case 0:
    case 0xfe:
        self->state_19 = 1;
    case 1:
        node_panel_record_step(payload8);
        panel_record_update_corners(payload8);
        if (((Payload *)self->payload_24)->mode_00 == 1) {
            menu_node_draw_sprite_layers(self->payload_24);
            switch (child->mode_18) {
            case 0: label_node_draw_two_line_entry(self->payload_24); break;
            case 1: label_node_draw_selection_row(self->payload_24); break;
            case 2: label_node_draw_cupil_entry(self->payload_24); break;
            case 3:
                payload = (Payload *)self->payload_24;
                x = (s16)payload->x_2C;
                y = (s16)payload->y_30;
                saved = text_style_get_depth();
                text_style_set_depth(lbl_8034ACA0 + payload->offset_74);
                text_colour_stack_push();
                text_style_set_colour(0xFF201008);
                text_queue_at_position((s16)(x + 0x10), (s16)(y + 0x11), party_current_title_name());
                text_colour_stack_pop(1);
                text_style_set_depth(saved);
                break;
            }
        }
        break;
    case 0x64:
        self->state_19 = 0xff;
        break;
    case 0xff:
        menu_node_free_record(self->payload_24);
        self->flags_18 |= 0x40;
        break;
    }
}

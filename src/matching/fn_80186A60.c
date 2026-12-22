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
extern const f32 lbl_8034B2A8;
extern void node_panel_record_step(Payload *payload);
extern void panel_record_update_corners(Payload *payload);
extern void menu_node_draw_sprite_layers(void *payload);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_queue_at_position(s16 x, s16 y, void *text);
extern void text_colour_stack_pop(s32 amount);
extern void menu_node_free_record(void *payload);

__declspec(section ".sdata2") extern char item_panel_header_left_text[];
extern char item_panel_header_right_text[];
extern void item_panel_draw_crew_roles(s16 x, s16 y, void *entries);

static inline void draw_header(Payload *payload)
{
    s32 left;
    s32 top;
    s16 x;
    s16 y;
    Child *child;
    f32 saved;

    child = payload->child_BC;
    x = (s16)payload->x_2C;
    y = (s16)payload->y_30;
    saved = text_style_get_depth();
    text_style_set_depth(lbl_8034B2A8);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    left = x;
    text_queue_at_position((s16)(left + 152), (s16)(top = y + 4), item_panel_header_left_text);
    text_queue_at_position((s16)(left + 320), (s16)top, item_panel_header_right_text);
    item_panel_draw_crew_roles(x, y, child);
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}

void item_panel_run_list_node(Node *arg0) {
    Node *self = arg0;
    Payload *payload8 = (Payload *)((char *)self->payload_24 + 8);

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
            draw_header((Payload *)self->payload_24);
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

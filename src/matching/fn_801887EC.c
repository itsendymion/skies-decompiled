typedef signed char s8;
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
    s8 kind_00;
    u8 pad_01[2];
    u8 flag_03;
} Child;

typedef struct Payload {
    s32 mode_00;
    s32 slot_04;
    u8 pad_08[0x24];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 offset_74;
    u8 pad_78[0x44];
    Child *child_BC;
} Payload;

typedef struct Slot {
    u8 pad_00[0x24];
    Payload *payload_24;
} Slot;

extern s32 reset_in_progress;
extern Slot *menu_screen_table[];
extern char command_list_help_text1[];
extern char command_list_help_text2[];
extern char command_list_help_text3[];
extern char command_list_help_text4[];
extern char command_list_help_text5[];
extern void node_panel_record_step(Payload *payload);
extern void panel_record_update_corners(Payload *payload);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void command_list_draw_items(void *payload);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_queue_at_position(s16 x, s16 y, void *text);
extern void text_colour_stack_pop(s32 amount);
extern void menu_node_free_record(void *payload);

void command_list_node_callback(Node *arg0) {
    char *text;
    s32 slot;
    Payload *payload;
    f32 saved;
    s16 x;
    s16 y;
    Node *self = arg0;
    Payload *payload8 = (Payload *)((char *)self->payload_24 + 8);
    Child *child;

    child = ((Payload *)self->payload_24)->child_BC;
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
            if ((s32)child->flag_03 == 1) {
                command_list_draw_items(self->payload_24);
            } else {
                switch (child->kind_00) {
                case 1:
                    slot = 0x3a;
                    text = command_list_help_text3;
                    break;
                case 0:
                    slot = 0x33;
                    text = command_list_help_text2;
                    break;
                case 3:
                    slot = 0x41;
                    text = command_list_help_text1;
                    break;
                case 2:
                    slot = 0x48;
                    text = command_list_help_text4;
                    break;
                case 4:
                    slot = 0x4f;
                    text = command_list_help_text5;
                    break;
                }
                if (slot != ((Payload *)self->payload_24)->slot_04) {
                    payload = menu_screen_table[4 + slot]->payload_24;
                    x = (s16)payload->x_2C;
                    y = (s16)payload->y_30;
                    text_colour_stack_push();
                    text_style_set_colour(0xFF201008);
                    saved = text_style_get_depth();
                    text_style_set_depth(((Payload *)self->payload_24)->offset_74);
                    text_queue_at_position((s16)(x + 0x34), (s16)(y + 0x0C), text);
                    text_style_set_depth(saved);
                    text_colour_stack_pop(1);
                }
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

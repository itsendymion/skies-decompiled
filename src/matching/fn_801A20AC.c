typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CardMenuHighlightSlotButtonsPanel {
    char pad_00[0x28];
    void *node_28;
} CardMenuHighlightSlotButtonsPanel;

typedef struct CardMenuHighlightSlotButtonsData {
    char pad_00[0x04];
    u8 state_04;
    char pad_05[0x218 - 0x05];
    CardMenuHighlightSlotButtonsPanel *left_218;
    CardMenuHighlightSlotButtonsPanel *right_21C;
    char pad_220[0x25C - 0x220];
    s32 left_ready_25C;
    s32 right_ready_260;
} CardMenuHighlightSlotButtonsData;

typedef struct CardMenuHighlightSlotButtonsObject {
    char pad_00[0x24];
    CardMenuHighlightSlotButtonsData *data_24;
} CardMenuHighlightSlotButtonsObject;

extern void panel_record_set_animation_state(void *node, u16 icon, s32 mode);

static inline s32 select_icon(u8 state, u8 wanted)
{
    s32 icon = 0x14;

    if (state == wanted) {
        icon = 0x15;
    }
    return icon;
}

void card_menu_highlight_slot_buttons(CardMenuHighlightSlotButtonsObject *object)
{
    s32 second = 0;
    s32 first = 0;
    CardMenuHighlightSlotButtonsData *data;
    void *node;
    u16 icon;

    data = object->data_24;
    if (data->state_04 == 2) {
        if (data->right_ready_260 != 1) {
            data->state_04 = 1;
            second = 1;
        }
        data = object->data_24;
        if (data->left_ready_25C != 1) {
            data->state_04 = 0;
            first = 1;
        }
    } else {
        if (data->left_ready_25C != 1) {
            first = 1;
        } else if (data->right_ready_260 != 1) {
            data->state_04 = 1;
        }
        data = object->data_24;
        if (data->right_ready_260 != 1) {
            second = 1;
        } else if (data->left_ready_25C != 1) {
            data->state_04 = 0;
        }
    }
    data = object->data_24;
    node = data->left_218->node_28;
    if (first != 0) {
        icon = select_icon(data->state_04, 0);
    } else {
        icon = 0x14;
    }
    panel_record_set_animation_state(node, icon, 0);
    data = object->data_24;
    node = data->right_21C->node_28;
    if (second != 0) {
        icon = select_icon(data->state_04, 1);
    } else {
        icon = 0x14;
    }
    panel_record_set_animation_state(node, icon, 0);
}

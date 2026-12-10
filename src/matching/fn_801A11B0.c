typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801A11B0Widget {
    u8 pad_00[0x28];
    void *handle_28;
} Fn801A11B0Widget;

typedef struct Fn801A11B0Inner {
    u8 mode;
    u8 type;
    u8 state;
    u8 previous_state;
    u8 cursor;
    u8 pad_05[0x13];
    f32 value_18;
    u8 pad_1C[0x1FC];
    Fn801A11B0Widget *left_218;
    Fn801A11B0Widget *right_21C;
    u8 pad_220[0x3C];
    s32 resource_a;
    s32 resource_b;
} Fn801A11B0Inner;

typedef struct Fn801A11B0Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn801A11B0Inner *inner_24;
} Fn801A11B0Object;

typedef struct Fn801A11B0Controller {
    u8 pad_00[8];
    u32 flags_08;
} Fn801A11B0Controller;

typedef struct Fn801A11B0Global {
    u8 pad_00[0x14];
    u32 field_14;
    u8 pad_18[0x4C];
    u32 field_64;
} Fn801A11B0Global;

extern Fn801A11B0Controller *pad_record_table[];
extern Fn801A11B0Global lbl_803081CC;
extern const f32 lbl_8034B658;
extern const f32 lbl_8034B648;

extern void save_display_fade_create(Fn801A11B0Object *object, u32 mode);
extern int card_menu_any_display_animating(Fn801A11B0Object *object);
extern s32 memory_card_probe_status(u8 mode);
extern int menu_input_fires(void *manager, int slot);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id, f32 value);
extern void card_menu_highlight_slot_buttons(Fn801A11B0Object *object);
extern void card_menu_set_help_text(Fn801A11B0Object *object, int value);

static inline u8 select_value(Fn801A11B0Inner *inner)
{
    u8 value = 11;

    if (inner->type == 0) {
        value = 1;
    }
    return value;
}

void card_menu_choose_channel(Fn801A11B0Object *object)
{
    int value;
    u32 flags;

    if (lbl_8034B658 != object->inner_24->value_18) {
        save_display_fade_create(object, 1);
    }
    if (card_menu_any_display_animating(object) != 0) {
        return;
    }
    if (lbl_803081CC.field_14 == 0 && lbl_803081CC.field_64 == 0) {
        object->inner_24->resource_a = memory_card_probe_status(0);
        object->inner_24->resource_b = memory_card_probe_status(1);
        object->inner_24->previous_state = object->inner_24->state;
        object->inner_24->state = 0;
        if (object->inner_24->resource_a != 1) {
            object->inner_24->state++;
        }
        if (object->inner_24->resource_b != 1) {
            object->inner_24->state++;
        }
    }
    if (menu_input_fires(0, 4) != 0 || menu_input_fires(0, 5) != 0) {
        if (object->inner_24->state == 2) {
            menu_sound_play(4);
            object->inner_24->cursor++;
            object->inner_24->cursor &= 1;
        }
        return;
    }
    flags = pad_record_table[0]->flags_08;
    if ((flags & 0x100) != 0) {
        if (object->inner_24->state == 0) {
            menu_sound_play(3);
            return;
        }
        if (object->inner_24->cursor != 2) {
            menu_sound_play(2);
            if (object->inner_24->cursor == 0) {
                panel_record_set_animation_state(object->inner_24->left_218->handle_28, 0x14, 0);
                panel_record_start_transition(object->inner_24->right_21C->handle_28, 6, 5, lbl_8034B648);
                panel_record_set_animation_state(object->inner_24->right_21C->handle_28, 0xF, 0);
            } else {
                panel_record_start_transition(object->inner_24->left_218->handle_28, 6, 5, lbl_8034B648);
                panel_record_set_animation_state(object->inner_24->left_218->handle_28, 0xF, 0);
                panel_record_set_animation_state(object->inner_24->right_21C->handle_28, 0x14, 0);
            }
            card_menu_set_help_text(object, 0x11);
            object->state_19 = 5;
            return;
        }
        goto close_menu;
    }
    if ((flags & 0x200) != 0) {
    close_menu:
        panel_record_set_animation_state(object->inner_24->left_218->handle_28, 0x14, 0);
        panel_record_set_animation_state(object->inner_24->right_21C->handle_28, 0x14, 0);
        object->state_19 = 0x1C;
        return;
    }
    if ((flags & 0x400) != 0) {
        object->state_19 = 0x1E;
        return;
    }
    card_menu_highlight_slot_buttons(object);
    if (object->inner_24->state != 0) {
        value = select_value(object->inner_24);
    } else {
        value = 4;
    }
    card_menu_set_help_text(object, value);
}


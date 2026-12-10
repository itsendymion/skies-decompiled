typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801A0FD8Target {
    u8 pad_00[0x54];
    u16 field_54;
} Fn801A0FD8Target;

typedef struct Fn801A0FD8Interpolator {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0E];
    Fn801A0FD8Target *value_28;
} Fn801A0FD8Interpolator;

typedef struct Fn801A0FD8Payload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[4];
    u8 state_09;
    u8 pad_0A[0x0E];
    f32 value_18;
    f32 value_1C;
    u8 pad_20[0x1F0];
    Fn801A0FD8Interpolator *interpolator_210;
    u8 pad_214[8];
    Fn801A0FD8Interpolator *interpolator_21C;
    u8 pad_220[0x3C];
    int slot_25C[16];
} Fn801A0FD8Payload;

typedef struct Fn801A0FD8Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn801A0FD8Payload *payload_24;
} Fn801A0FD8Object;

extern const f32 lbl_8034B650;
extern const f32 lbl_8034B658;
extern const f32 lbl_8034B65C;
extern const f32 lbl_8034B660;
extern const f32 lbl_8034B668;

extern s32 memory_card_probe_status(u8 mode);
extern void save_display_fade_create(Fn801A0FD8Object *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(Fn801A0FD8Object *object, int index);
extern int card_menu_any_display_animating(Fn801A0FD8Object *object);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_start_y_move(void *target, u16 target_id, f32 value,
                        u16 duration);
extern void panel_record_start_transition(void *target, u16 arg2, u16 arg3, f32 value);

void save_menu_card_probe(Fn801A0FD8Object *object) {
    int result;
    u8 index;

    object->payload_24->slot_25C[object->payload_24->mode_04] =
        memory_card_probe_status(object->payload_24->mode_04);

    if (object->payload_24->slot_25C[object->payload_24->mode_04] != 0) {
        object->payload_24->state_09 = 0;
        if (lbl_8034B658 != object->payload_24->value_18) {
            save_display_fade_create(object, 1);
        }
        panel_record_start_if_target_changed(object->payload_24->interpolator_210->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->interpolator_210->value_28, 0xF, 0);
        index = save_menu_help_message_index(
            object->payload_24->mode_04,
            object->payload_24->slot_25C[object->payload_24->mode_04]);
        card_menu_set_help_text(object, index);
        menu_sound_play(3);
        object->state_19 = 0x0B;
        result = 0;
    } else {
        result = 1;
    }

    if (result != 0 && card_menu_any_display_animating(object) == 0 &&
        object->payload_24->mode_04 < 2) {
        if (object->payload_24->mode_04 == 1) {
            panel_record_start_y_move(object->payload_24->interpolator_21C->value_28, 3,
                        lbl_8034B668, 4);
            panel_record_set_animation_state(object->payload_24->interpolator_21C->value_28, 0xF,
                        0);
        }
        object->payload_24->interpolator_210->state_19 = 1;
        object->payload_24->interpolator_210->value_28->field_54 = 1;
        object->payload_24->value_1C = lbl_8034B65C;
        panel_record_start_transition(object->payload_24->interpolator_210->value_28, 6, 4,
                    lbl_8034B660);
        panel_record_set_animation_state(object->payload_24->interpolator_210->value_28, 0xF, 0);
        save_display_fade_create(object, 0);
        object->state_19 = 6;
    }
}

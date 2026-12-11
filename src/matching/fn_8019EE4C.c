typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuTimedMessageInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuTimedMessageInterpolator;

typedef struct CardMenuTimedMessagePayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[4];
    u8 state_09;
    u8 pad_0A[2];
    int count_0C;
    u8 pad_10[8];
    f32 value_18;
    u8 pad_1C[0x1F4];
    CardMenuTimedMessageInterpolator *interpolator_210;
    u8 pad_214[0x48];
    int slot_25C[16];
} CardMenuTimedMessagePayload;

typedef struct CardMenuTimedMessageObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuTimedMessagePayload *payload_24;
} CardMenuTimedMessageObject;

typedef struct CardMenuTimedMessageController {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuTimedMessageController;

extern const f32 lbl_8034B650;
extern const f32 lbl_8034B658;
extern CardMenuTimedMessageController *pad_record_table[];

extern int card_menu_show_slot_rows(CardMenuTimedMessageObject *object, u32 mode);
extern int memory_card_probe_status(u8 mode);
extern void save_display_fade_create(CardMenuTimedMessageObject *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(CardMenuTimedMessageObject *object, int index);
extern int card_menu_any_display_animating(CardMenuTimedMessageObject *object);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(CardMenuTimedMessageInterpolator *interpolator, u16 duration,
                        u16 target_id, f32 value);

void card_menu_timed_message(CardMenuTimedMessageObject *object) {
    u8 index;

    if (card_menu_any_display_animating(object) != 0) {
        return;
    }

    if (object->payload_24->count_0C != 0) {
        object->payload_24->count_0C--;
    }

    if (object->payload_24->count_0C == 0 ||
        (pad_record_table[0]->flags_08 & 0x300) != 0) {
        card_menu_show_slot_rows(object, 1);
        save_display_fade_create(object, 1);
        panel_record_start_if_target_changed(object->payload_24->interpolator_210->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->interpolator_210->value_28, 0x0F, 0);
        object->state_19 = 0x16;
    } else if ((pad_record_table[0]->flags_08 & 0x400) != 0) {
        object->state_19 = 0x1E;
    }

    object->payload_24->slot_25C[object->payload_24->mode_04] =
        memory_card_probe_status(object->payload_24->mode_04);

    if (object->payload_24->slot_25C[object->payload_24->mode_04] == 0) {
        return;
    }

    object->payload_24->state_09 = 0;
    if (lbl_8034B658 != object->payload_24->value_18) {
        save_display_fade_create(object, 1);
    }
    panel_record_start_if_target_changed(object->payload_24->interpolator_210->value_28, 6, 4,
                lbl_8034B650);
    panel_record_set_animation_state(object->payload_24->interpolator_210->value_28, 0x0F, 0);
    index = save_menu_help_message_index(
        object->payload_24->mode_04,
        object->payload_24->slot_25C[object->payload_24->mode_04]);
    card_menu_set_help_text(object, index);
    menu_sound_play(3);
    object->state_19 = 0x0B;
}

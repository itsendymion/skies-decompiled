typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuProbeWhenSettledInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuProbeWhenSettledInterpolator;

typedef struct CardMenuProbeWhenSettledResource {
    u8 pad_00[0x28];
    void *inner_28;
} CardMenuProbeWhenSettledResource;

typedef struct CardMenuProbeWhenSettledPayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[4];
    u8 state_09;
    u8 pad_0A[0x0E];
    f32 value_18;
    u8 pad_1C[0x1F4];
    CardMenuProbeWhenSettledInterpolator *interpolator_210;
    u8 pad_214[0x48];
    int slot_25C[16];
} CardMenuProbeWhenSettledPayload;

typedef struct CardMenuProbeWhenSettledObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuProbeWhenSettledPayload *payload_24;
} CardMenuProbeWhenSettledObject;

extern const f32 lbl_8034B650;
extern const f32 lbl_8034B658;

extern int memory_card_probe_status(u8 mode);
extern void save_display_fade_create(CardMenuProbeWhenSettledObject *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(CardMenuProbeWhenSettledObject *object, int index);
extern int card_menu_any_display_animating(CardMenuProbeWhenSettledObject *object);
extern void menu_sound_play(u32 index);
extern int menu_input_fires(void *manager, int slot);
extern void panel_record_finish_animation(void *resource);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *interpolator, u16 duration, u16 target_id,
                        f32 value);

void card_menu_probe_when_settled(CardMenuProbeWhenSettledObject *object) {
    int i;
    u8 index;

    if (card_menu_any_display_animating(object) != 0 && menu_input_fires(0, 4) == 0 &&
        menu_input_fires(0, 5) == 0) {
        return;
    }

    for (i = 0; i < 7; i++) {
        if (*(CardMenuProbeWhenSettledResource **)((u8 *)object->payload_24 + 0x20C +
                                     (i + 7) * 4) != 0 &&
            (*(CardMenuProbeWhenSettledResource **)((u8 *)object->payload_24 + 0x20C +
                                      (i + 7) * 4))->inner_28 != 0) {
            panel_record_finish_animation(
                (*(CardMenuProbeWhenSettledResource **)((u8 *)object->payload_24 + 0x20C +
                                          (i + 7) * 4))->inner_28);
        }
    }

    object->state_19 = 9;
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
    }
}

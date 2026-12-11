typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CardMenuProbeThenScanInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuProbeThenScanInterpolator;

typedef struct CardMenuProbeThenScanPayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 state_05;
    u8 state_06;
    u8 state_07;
    u8 pad_08;
    u8 state_09;
    u8 pad_0A[0x0E];
    f32 value_18;
    u8 pad_1C[0x1F4];
    CardMenuProbeThenScanInterpolator *interpolator_210;
    u8 pad_214[0x38];
    void *field_24C;
    u8 pad_250[0x0C];
    int slot_25C[16];
} CardMenuProbeThenScanPayload;

typedef struct CardMenuProbeThenScanObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuProbeThenScanPayload *payload_24;
} CardMenuProbeThenScanObject;

extern const f32 lbl_8034B650;
extern const f32 lbl_8034B658;

extern s32 memory_card_probe_status(u8 mode);
extern void save_display_fade_create(CardMenuProbeThenScanObject *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(CardMenuProbeThenScanObject *object, int index);
extern int card_menu_any_display_animating(CardMenuProbeThenScanObject *object);
extern void *memory_card_create_scan_task(CardMenuProbeThenScanObject *object);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(CardMenuProbeThenScanInterpolator *interpolator, u16 duration,
                        u16 target_id, f32 value);

void card_menu_probe_then_scan(CardMenuProbeThenScanObject *object) {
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

    if (result != 0 && card_menu_any_display_animating(object) == 0) {
        card_menu_set_help_text(object, 0x11);
        object->payload_24->state_07 = 0;
        object->payload_24->state_05 = 0;
        object->payload_24->state_06 = 0;
        object->payload_24->field_24C = memory_card_create_scan_task(object);
        object->state_19 = 7;
    }
}

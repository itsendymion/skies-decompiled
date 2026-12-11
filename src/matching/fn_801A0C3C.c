typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CardMenuActOnScanInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuActOnScanInterpolator;

typedef struct CardMenuActOnScanState {
    u8 pad_00[1];
    u8 state_01;
    u8 pad_02[2];
    u8 mode_04;
    u8 pad_05[4];
    u8 state_09;
    u8 pad_0A[0x0A];
    void *field_14;
    u8 pad_18[0x1F8];
    CardMenuActOnScanInterpolator *interpolator_210;
    u8 pad_214[0x3C];
    int field_250;
    u8 pad_254[8];
    int slot_25C[4];
    u8 field_26C;
} CardMenuActOnScanState;

typedef struct CardMenuActOnScanObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuActOnScanState *state;
} CardMenuActOnScanObject;

extern const float lbl_8034B650;

extern void card_menu_show_slot_rows(CardMenuActOnScanObject *object, u32 mode);
extern void card_menu_file_list_entry(CardMenuActOnScanObject *object);
extern void save_display_fade_create(CardMenuActOnScanObject *object, u32 mode);
extern int save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(CardMenuActOnScanObject *object, int index);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id,
                        float value);

void card_menu_act_on_scan(CardMenuActOnScanObject *object) {
    int index;

    if (object->state->field_250 != 0) {
        if (object->state->slot_25C[object->state->mode_04] != 0) {
            menu_sound_play(3);
            panel_record_start_if_target_changed(object->state->interpolator_210->value_28, 6, 4,
                        lbl_8034B650);
            panel_record_set_animation_state(object->state->interpolator_210->value_28, 0xF, 0);
            save_display_fade_create(object, 1);
            index = save_menu_help_message_index(
                object->state->mode_04,
                object->state->slot_25C[object->state->mode_04]);
            card_menu_set_help_text(object, index);
            object->state_19 = 0x17;
        } else if (object->state->state_01 == 1) {
            card_menu_file_list_entry(object);
            card_menu_show_slot_rows(object, 0);
            save_display_fade_create(object, 1);
            panel_record_start_if_target_changed(object->state->interpolator_210->value_28, 6, 4,
                        lbl_8034B650);
            panel_record_set_animation_state(object->state->interpolator_210->value_28, 0xF, 0);
            object->state->state_09 = 0;
            object->state_19 = 8;
        } else if (object->state->field_14 != 0) {
            card_menu_set_help_text(object, 5);
            card_menu_show_slot_rows(object, 0);
            object->state->state_09 = 0;
            save_display_fade_create(object, 1);
            panel_record_start_if_target_changed(object->state->interpolator_210->value_28, 6, 4,
                        lbl_8034B650);
            panel_record_set_animation_state(object->state->interpolator_210->value_28, 0xF, 0);
            object->state_19 = 8;
        } else {
            object->state->slot_25C[object->state->mode_04] = 6;
            card_menu_set_help_text(
                object,
                save_menu_help_message_index(object->state->mode_04,
                            object->state->slot_25C[object->state->mode_04]));
            object->state->field_26C = 3;
            menu_sound_play(3);
            save_display_fade_create(object, 1);
            panel_record_start_if_target_changed(object->state->interpolator_210->value_28, 6, 4,
                        lbl_8034B650);
            panel_record_set_animation_state(object->state->interpolator_210->value_28, 0xF, 0);
            object->state_19 = 0x0B;
        }
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuConfirmSaveOrLoadTarget {
    u8 pad_00[0x54];
    u16 field_54;
} CardMenuConfirmSaveOrLoadTarget;

typedef struct CardMenuConfirmSaveOrLoadInterpolator {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0E];
    CardMenuConfirmSaveOrLoadTarget *value_28;
} CardMenuConfirmSaveOrLoadInterpolator;

typedef struct CardMenuConfirmSaveOrLoadPayload {
    u8 pad_00[1];
    u8 mode_01;
    u8 pad_02[2];
    u8 mode_04;
    u8 pad_05[2];
    u8 field_07;
    u8 field_08;
    u8 state_09;
    u8 pad_0A[0x0E];
    f32 value_18;
    f32 value_1C;
    u8 pad_20[0x1F0];
    CardMenuConfirmSaveOrLoadInterpolator *interpolator_210;
    u8 pad_214[0x0C];
    CardMenuConfirmSaveOrLoadInterpolator *interpolator_220;
    CardMenuConfirmSaveOrLoadInterpolator *interpolator_224;
    u8 pad_228[0x30];
    void *resource_258;
    int slot_25C[16];
} CardMenuConfirmSaveOrLoadPayload;

typedef struct CardMenuConfirmSaveOrLoadObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuConfirmSaveOrLoadPayload *payload_24;
    void *field_28;
} CardMenuConfirmSaveOrLoadObject;

typedef struct CardMenuConfirmSaveOrLoadController {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuConfirmSaveOrLoadController;

extern const f32 lbl_8034B650;
extern const f32 lbl_8034B658;
extern const f32 lbl_8034B65C;
extern const f32 lbl_8034B660;
extern const f32 lbl_8034B64C;
extern CardMenuConfirmSaveOrLoadController *pad_record_table[];
extern char save_file_name[];
extern u32 card_write_in_progress;
extern u32 lbl_803475E0;

extern int menu_input_fires(int controller, int input);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void card_menu_show_slot_rows(CardMenuConfirmSaveOrLoadObject *object, u32 mode);
extern void save_file_name_for_index(u16 index, char *path);
extern void *save_buffer_prepare_write(void *object, u8 index, char *path);
extern void memory_card_clear_transfer_counters(int index);
extern void save_display_fade_create(CardMenuConfirmSaveOrLoadObject *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(CardMenuConfirmSaveOrLoadObject *object, int index);
extern int memory_card_probe_status(u8 mode);

#define payload (object->payload_24)

void card_menu_confirm_save_or_load(CardMenuConfirmSaveOrLoadObject *object) {
    u8 index;
    u32 value;

    if (menu_input_fires(0, 4) != 0 || menu_input_fires(0, 5) != 0) {

        {
            CardMenuConfirmSaveOrLoadPayload *display_payload = object->payload_24;

            value = 0x14;
            display_payload->field_08++;
            object->payload_24->field_08 &= 1;
            display_payload = object->payload_24;
            if (display_payload->field_08 == 0) {
                value = 0x15;
            }
            panel_record_set_animation_state(display_payload->interpolator_220->value_28,
                        value, 0);
        }
        value = 0x14;
        if (payload->field_08 == 1) {
            value = 0x15;
        }
        panel_record_set_animation_state(payload->interpolator_224->value_28, value, 0);
        menu_sound_play(4);
    } else {
        if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
        state10:
                panel_record_start_transition(object->payload_24->interpolator_220->value_28,
                            6, 5, lbl_8034B64C);
                panel_record_set_animation_state(
                    object->payload_24->interpolator_220->value_28, 0x1A, 2);
                panel_record_start_transition(object->payload_24->interpolator_224->value_28,
                            6, 5, lbl_8034B64C);
                panel_record_set_animation_state(
                    object->payload_24->interpolator_224->value_28, 0x1A, 0);
                card_menu_show_slot_rows(object, 1);
                if (object->payload_24->mode_01 == 0) {
                    object->payload_24->state_09 = 0;
                }
                object->state_19 = 0x10;
            } else if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
                if (object->payload_24->field_08 == 1) {
                    menu_sound_play(2);
                    goto state10;
                }
                if (object->payload_24->mode_01 == 1) {
                    panel_record_start_transition(
                        object->payload_24->interpolator_224->value_28, 6, 5,
                        lbl_8034B64C);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_224->value_28, 0x1A,
                        0);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_220->value_28, 0x18,
                        0);
                    save_display_fade_create(object, 0);
                    object->payload_24->interpolator_210->state_19 = 1;
                    object->payload_24->interpolator_210->value_28->field_54 =
                        1;
                    object->payload_24->value_1C = lbl_8034B65C;
                    panel_record_start_transition(
                        object->payload_24->interpolator_210->value_28, 6, 4,
                        lbl_8034B660);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_210->value_28, 0x0F,
                        0);
                    card_menu_set_help_text(object, 0x25);
                } else {
                    menu_sound_play(2);
                    panel_record_start_transition(
                        object->payload_24->interpolator_224->value_28, 6, 5,
                        lbl_8034B64C);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_224->value_28, 0x1A,
                        0);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_220->value_28, 0x18,
                        0);
                    {
                        CardMenuConfirmSaveOrLoadPayload *resource_payload = object->payload_24;
                        save_file_name_for_index(resource_payload->field_07,
                                    save_file_name);
                    }
                    object->payload_24->resource_258 = save_buffer_prepare_write(
                        object->field_28, object->payload_24->mode_04,
                        save_file_name);
                    memory_card_clear_transfer_counters(object->payload_24->mode_04);
                    save_display_fade_create(object, 0);
                    object->payload_24->interpolator_210->state_19 = 1;
                    object->payload_24->interpolator_210->value_28->field_54 =
                        0;
                    object->payload_24->value_1C = lbl_8034B65C;
                    panel_record_start_transition(
                        object->payload_24->interpolator_210->value_28, 6, 4,
                        lbl_8034B660);
                    panel_record_set_animation_state(
                        object->payload_24->interpolator_210->value_28, 0x0F,
                        0);
                    card_menu_set_help_text(object, 8);
                    card_write_in_progress = 1;
                    lbl_803475E0 = 1;
                }
            state11:
                object->state_19 = 0x11;
            } else if ((pad_record_table[0]->flags_08 & 0x400) != 0) {
                object->state_19 = 0x1E;
            }
    }

    object->payload_24->slot_25C[object->payload_24->mode_04] =
        memory_card_probe_status(object->payload_24->mode_04);
    if (object->payload_24->slot_25C[object->payload_24->mode_04] != 0) {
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
}

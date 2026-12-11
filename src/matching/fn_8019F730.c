typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuStartLoadOrWriteInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuStartLoadOrWriteInterpolator;

typedef struct CardMenuStartLoadOrWriteResource {
    void *inner;
} CardMenuStartLoadOrWriteResource;

typedef struct CardMenuStartLoadOrWritePayload {
    u8 pad_00[1];
    u8 mode_01;
    u8 pad_02[7];
    u8 state_09;
    u8 pad_0A[0x206];
    CardMenuStartLoadOrWriteInterpolator *interpolator_210;
    u8 pad_214[0x0C];
    CardMenuStartLoadOrWriteInterpolator *interpolator_220;
    CardMenuStartLoadOrWriteInterpolator *interpolator_224;
    u8 pad_228[0x30];
    CardMenuStartLoadOrWriteResource *resource_258;
} CardMenuStartLoadOrWritePayload;

typedef struct CardMenuStartLoadOrWriteObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuStartLoadOrWritePayload *payload_24;
} CardMenuStartLoadOrWriteObject;

extern const f32 lbl_8034B64C;
extern const f32 lbl_8034B650;
extern u32 card_write_in_progress;
extern u32 lbl_803475E0;

extern int memory_card_start_read(CardMenuStartLoadOrWriteObject *object);
extern int card_menu_any_display_animating(CardMenuStartLoadOrWriteObject *object);
extern void memory_card_clear_save_phase(CardMenuStartLoadOrWriteObject *object);
extern void memory_card_free_descriptor_buffer(CardMenuStartLoadOrWriteResource *resource);
extern void save_display_fade_create(CardMenuStartLoadOrWriteObject *object, u32 mode);
extern void card_menu_set_help_text(CardMenuStartLoadOrWriteObject *object, u8 index);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *interpolator, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_start_transition(void *interpolator, u16 duration, u16 target_id,
                        f32 value);

void card_menu_start_load_or_write(CardMenuStartLoadOrWriteObject *object) {
    if (card_menu_any_display_animating(object) == 0) {
        if (object->payload_24->mode_01 == 1) {
            if (memory_card_start_read(object) == 0) {
                object->payload_24->state_09 = 0;
                memory_card_free_descriptor_buffer(object->payload_24->resource_258);
                object->payload_24->resource_258 = 0;
                card_menu_set_help_text(object, 0x28);
                menu_sound_play(3);
                panel_record_start_if_target_changed(object->payload_24->interpolator_210->value_28,
                            6, 4, lbl_8034B650);
                panel_record_set_animation_state(object->payload_24->interpolator_210->value_28,
                            0x0F, 0);
                panel_record_start_transition(object->payload_24->interpolator_220->value_28,
                            6, 5, lbl_8034B64C);
                panel_record_set_animation_state(object->payload_24->interpolator_220->value_28,
                            0x1A, 2);
                panel_record_start_transition(object->payload_24->interpolator_224->value_28,
                            6, 5, lbl_8034B64C);
                panel_record_set_animation_state(object->payload_24->interpolator_224->value_28,
                            0x1A, 0);
                save_display_fade_create(object, 1);
                card_write_in_progress = 0;
                lbl_803475E0 = 0;
                object->state_19 = 0x17;
            } else {
                object->state_19 = 0x12;
            }
        } else {
            memory_card_clear_save_phase(object);
            object->state_19 = 0x14;
        }
    }
}

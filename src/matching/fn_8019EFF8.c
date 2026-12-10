typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn8019EFF8Display {
    u8 pad_00[0x28];
    void *value_28;
} Fn8019EFF8Display;

typedef struct Fn8019EFF8Record {
    u8 pad_00[0x20];
    u32 state_20;
    u8 pad_24[8];
} Fn8019EFF8Record;

typedef struct Fn8019EFF8Header {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[2];
    u8 index_07;
    u8 pad_08;
    u8 state_09;
    u8 pad_0A[2];
    s32 counter_0C;
} Fn8019EFF8Header;

typedef struct Fn8019EFF8Payload {
    union {
        Fn8019EFF8Header header;
        Fn8019EFF8Record records_00[10];
    };
    u8 pad_1B8[0x20];
    Fn8019EFF8Record copied_1D8;
    u8 pad_204[0x0C];
    Fn8019EFF8Display *display_210;
    u8 pad_214[0x0C];
    Fn8019EFF8Display *display_220;
    Fn8019EFF8Display *display_224;
    u8 pad_228[0x30];
    void *resource_258;
} Fn8019EFF8Payload;

typedef struct Fn8019EFF8Object {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8019EFF8Payload *payload_24;
} Fn8019EFF8Object;

extern const f32 lbl_8034B64C;
extern const f32 lbl_8034B650;

extern int memory_card_write_save(Fn8019EFF8Object *object, s32 *result);
extern void memory_card_free_descriptor_buffer(void *resource);
extern void save_display_fade_create(Fn8019EFF8Object *object, u32 mode);
extern void card_menu_set_help_text(Fn8019EFF8Object *object, int index);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void words_copy_block(void *source, void *destination, s32 size);

extern s32 card_write_in_progress;
extern s32 lbl_803475E0;

void card_menu_wait_save_written(Fn8019EFF8Object *object) {
    s32 result;

    if (memory_card_write_save(object, &result) == 0) {
        return;
    }

    if (result == 0) {
        words_copy_block(&object->payload_24->records_00[
                        object->payload_24->header.index_07].state_20,
                    &object->payload_24->copied_1D8, 0x2C);
        object->payload_24->records_00[
            object->payload_24->header.index_07].state_20 = 1;
        object->payload_24->header.state_09 = 0;
        memory_card_free_descriptor_buffer(object->payload_24->resource_258);
        object->payload_24->resource_258 = 0;
        card_menu_set_help_text(object, 0x0A);
        menu_sound_play(0x0D);
        panel_record_start_if_target_changed(object->payload_24->display_210->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->display_210->value_28, 0x0F, 0);
        save_display_fade_create(object, 1);
        panel_record_start_transition(object->payload_24->display_220->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->display_220->value_28, 0x1A, 2);
        panel_record_start_transition(object->payload_24->display_224->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->display_224->value_28, 0x1A, 0);
        card_write_in_progress = 0;
        lbl_803475E0 = 0;
        object->payload_24->header.counter_0C = 0x0A;
        object->state_19 = 0x15;
    } else if (result != -1) {
        object->payload_24->records_00[
            object->payload_24->header.index_07].state_20 = 2;
        object->payload_24->header.state_09 = 0;
        memory_card_free_descriptor_buffer(object->payload_24->resource_258);
        object->payload_24->resource_258 = 0;
        card_menu_set_help_text(object, 9);
        menu_sound_play(3);
        panel_record_start_if_target_changed(object->payload_24->display_210->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->display_210->value_28, 0x0F, 0);
        panel_record_start_transition(object->payload_24->display_220->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->display_220->value_28, 0x1A, 2);
        panel_record_start_transition(object->payload_24->display_224->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->display_224->value_28, 0x1A, 0);
        save_display_fade_create(object, 1);
        card_write_in_progress = 0;
        lbl_803475E0 = 0;
        object->state_19 = 0x17;
    }
}

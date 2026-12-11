typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CardMenuWaitSaveWrittenDisplay {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuWaitSaveWrittenDisplay;

typedef struct CardMenuWaitSaveWrittenRecord {
    u8 pad_00[0x20];
    u32 state_20;
    u8 pad_24[8];
} CardMenuWaitSaveWrittenRecord;

typedef struct CardMenuWaitSaveWrittenHeader {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[2];
    u8 index_07;
    u8 pad_08;
    u8 state_09;
    u8 pad_0A[2];
    s32 counter_0C;
} CardMenuWaitSaveWrittenHeader;

typedef struct CardMenuWaitSaveWrittenPayload {
    union {
        CardMenuWaitSaveWrittenHeader header;
        CardMenuWaitSaveWrittenRecord records_00[10];
    };
    u8 pad_1B8[0x20];
    CardMenuWaitSaveWrittenRecord copied_1D8;
    u8 pad_204[0x0C];
    CardMenuWaitSaveWrittenDisplay *display_210;
    u8 pad_214[0x0C];
    CardMenuWaitSaveWrittenDisplay *display_220;
    CardMenuWaitSaveWrittenDisplay *display_224;
    u8 pad_228[0x30];
    void *resource_258;
} CardMenuWaitSaveWrittenPayload;

typedef struct CardMenuWaitSaveWrittenObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuWaitSaveWrittenPayload *payload_24;
} CardMenuWaitSaveWrittenObject;

extern const f32 lbl_8034B64C;
extern const f32 lbl_8034B650;

extern int memory_card_write_save(CardMenuWaitSaveWrittenObject *object, s32 *result);
extern void memory_card_free_descriptor_buffer(void *resource);
extern void save_display_fade_create(CardMenuWaitSaveWrittenObject *object, u32 mode);
extern void card_menu_set_help_text(CardMenuWaitSaveWrittenObject *object, int index);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void words_copy_block(void *source, void *destination, s32 size);

extern s32 card_write_in_progress;
extern s32 lbl_803475E0;

void card_menu_wait_save_written(CardMenuWaitSaveWrittenObject *object) {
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

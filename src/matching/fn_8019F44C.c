typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CardMenuWaitReadAndRestoreInterpolator {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuWaitReadAndRestoreInterpolator;

typedef struct CardMenuWaitReadAndRestoreResource {
    void *inner;
} CardMenuWaitReadAndRestoreResource;

typedef struct CardMenuWaitReadAndRestoreRecord {
    u8 pad_00[0x20];
    s32 state_20;
    u8 pad_24[8];
} CardMenuWaitReadAndRestoreRecord;

typedef struct CardMenuWaitReadAndRestoreHeader {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[2];
    u8 index_07;
} CardMenuWaitReadAndRestoreHeader;

typedef struct CardMenuWaitReadAndRestorePayload {
    union {
        CardMenuWaitReadAndRestoreHeader header;
        CardMenuWaitReadAndRestoreRecord records[10];
    };
    u8 pad_1B8[0x58];
    CardMenuWaitReadAndRestoreInterpolator *interpolator_210;
    u8 pad_210[0x0C];
    CardMenuWaitReadAndRestoreInterpolator *interpolator_220;
    CardMenuWaitReadAndRestoreInterpolator *interpolator_224;
    u8 pad_228[0x30];
    CardMenuWaitReadAndRestoreResource *resource_258;
    s32 slot_25C[16];
} CardMenuWaitReadAndRestorePayload;

typedef struct CardMenuWaitReadAndRestoreObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuWaitReadAndRestorePayload *payload_24;
} CardMenuWaitReadAndRestoreObject;

extern u8 card_channel_records[];
extern const f32 lbl_8034B64C;
extern const f32 lbl_8034B650;
extern s32 card_write_in_progress;
extern s32 lbl_803475E0;

extern s32 memory_card_private_state(u8 mode, CardMenuWaitReadAndRestoreObject *object);
extern void save_object_set_progress(CardMenuWaitReadAndRestoreObject *object, u32 arg0, u32 arg1);
extern s32 save_checksum_words(const void *data, u32 size);
extern void save_restore_game_from_image(void *data);
extern s32 memory_card_map_status(s32 value);
extern void memory_card_free_descriptor_buffer(CardMenuWaitReadAndRestoreResource *resource);
extern void save_display_fade_create(CardMenuWaitReadAndRestoreObject *object, u32 mode);
extern void card_menu_set_help_text(CardMenuWaitReadAndRestoreObject *object, u8 index);
extern void menu_sound_play(u32 index);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);

void card_menu_wait_read_and_restore(CardMenuWaitReadAndRestoreObject *object) {
    int finish = 0;
    int special = 0;
    int result;

    result = memory_card_private_state(object->payload_24->header.mode_04, object);
    save_object_set_progress(object,
                *(u32 *)(card_channel_records +
                         object->payload_24->header.mode_04 * 0x50 + 0x0C),
                *(u32 *)(card_channel_records +
                         object->payload_24->header.mode_04 * 0x50 + 0x10));

    if (result == 0) {
        u8 *base = (u8 *)object->payload_24->resource_258->inner + 0x1440;
        u32 checksum = save_checksum_words(base, 0x31FC);

        if (checksum != *(u32 *)(base + 0x31FC)) {
            finish = 1;
            special = 1;
            object->payload_24->slot_25C[
                object->payload_24->header.mode_04] = 3;
        } else {
            save_restore_game_from_image(base);
            *(u8 *)((u8 *)object->payload_24 + 0x0A) = 1;
            *(s32 *)((u8 *)object->payload_24 + 0x0C) = 10;
            card_menu_set_help_text(object, 0x10);
            menu_sound_play(0x0D);
            panel_record_start_transition(object->payload_24->interpolator_220->value_28, 6, 5,
                        lbl_8034B64C);
            panel_record_set_animation_state(object->payload_24->interpolator_220->value_28, 0x1A, 2);
            panel_record_start_transition(object->payload_24->interpolator_224->value_28, 6, 5,
                        lbl_8034B64C);
            panel_record_set_animation_state(object->payload_24->interpolator_224->value_28, 0x1A, 0);
            memory_card_free_descriptor_buffer(object->payload_24->resource_258);
            object->payload_24->resource_258 = 0;
            object->state_19 = 0x13;
        }
    } else if (result != -1) {
        finish = 1;
        special = 0;
        object->payload_24->slot_25C[
            object->payload_24->header.mode_04] = memory_card_map_status(result);
    }

    if (finish != 0) {
        if (special != 0) {
            object->payload_24->records[object->payload_24->header.index_07].state_20 = 2;
        }
        *(u8 *)((u8 *)object->payload_24 + 9) = 0;
        memory_card_free_descriptor_buffer(object->payload_24->resource_258);
        object->payload_24->resource_258 = 0;
        card_menu_set_help_text(object, 0x28);
        menu_sound_play(3);
        panel_record_start_if_target_changed(object->payload_24->interpolator_210->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->interpolator_210->value_28, 0x0F, 0);
        panel_record_start_transition(object->payload_24->interpolator_220->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->interpolator_220->value_28, 0x1A, 2);
        panel_record_start_transition(object->payload_24->interpolator_224->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(object->payload_24->interpolator_224->value_28, 0x1A, 0);
        save_display_fade_create(object, 1);
        card_write_in_progress = 0;
        lbl_803475E0 = 0;
        object->state_19 = 0x17;
    }
}

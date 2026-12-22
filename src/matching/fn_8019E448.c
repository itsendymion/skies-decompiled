typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;

typedef struct CardMenuStartDisplayMovesValue {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuStartDisplayMovesValue;

typedef struct CardMenuStartDisplayMovesResource {
    u8 pad_00[0x28];
    CardMenuStartDisplayMovesValue *value_28;
} CardMenuStartDisplayMovesResource;

typedef struct CardMenuStartDisplayMovesPayload {
    u8 pad_00[0x20C];
    CardMenuStartDisplayMovesResource *resources[16];
} CardMenuStartDisplayMovesPayload;

typedef struct CardMenuStartDisplayMovesObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuStartDisplayMovesPayload *payload_24;
} CardMenuStartDisplayMovesObject;

typedef struct CardMenuStartDisplayMovesDisplayLoopState {
    int index;
} CardMenuStartDisplayMovesDisplayLoopState;

extern const f32 lbl_8034B63C;
extern const f32 lbl_8034B640;
extern const f32 lbl_8034B644;
extern const f32 lbl_8034B648;
extern const u8 card_menu_slot_row_moves[7][6];

extern int card_menu_any_display_animating(CardMenuStartDisplayMovesObject *object);
extern void panel_record_set_animation_state(void *target, u16 value, s16 arg2);
extern void panel_record_start_two_axis(void *record, u16 duration, u16 field_48,
                        f32 field_0c, f32 field_10);
extern int panel_record_start_if_target_changed(void *interpolator, u16 duration, u16 target_id,
                       f32 target);
extern void panel_record_start_transition(void *interpolator, u16 duration, s16 target_id,
                        f32 target);

void card_menu_start_display_moves(CardMenuStartDisplayMovesObject *object) {
    if (card_menu_any_display_animating(object) == 0) {
        CardMenuStartDisplayMovesDisplayLoopState display;
        const u8 (*table)[6];

        panel_record_start_two_axis(object->payload_24->resources[0]->value_28, 6, 5,
                    lbl_8034B63C, lbl_8034B640);
        panel_record_set_animation_state(object->payload_24->resources[0]->value_28, 0x0F, 0);

        display.index = 0;
        table = card_menu_slot_row_moves;
        for (; display.index < 7; display.index++) {
            if (object->payload_24->resources[table[display.index][0]] != 0 &&
                panel_record_start_if_target_changed(
                    object->payload_24
                        ->resources[table[display.index][0]]
                        ->value_28,
                    6, 5, lbl_8034B644) != 0) {
                panel_record_set_animation_state(
                    object->payload_24
                        ->resources[table[display.index][0]]
                        ->value_28,
                    0x0F, table[display.index][3]);
            }
        }

        if (panel_record_start_if_target_changed(object->payload_24->resources[2]->value_28, 6, 5,
                        lbl_8034B648) != 0) {
            panel_record_set_animation_state(object->payload_24->resources[2]->value_28, 0x0F, 4);
        }
        if (panel_record_start_if_target_changed(object->payload_24->resources[3]->value_28, 6, 5,
                        lbl_8034B648) != 0) {
            panel_record_set_animation_state(object->payload_24->resources[3]->value_28, 0x0F, 2);
        }
        panel_record_start_transition(object->payload_24->resources[4]->value_28, 6, -1,
                    lbl_8034B648);
        panel_record_set_animation_state(object->payload_24->resources[4]->value_28, 0x0F, 0);
        object->state_19 = 0x1D;
    }
}

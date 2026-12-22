typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuReturnFromSlotListDisplay {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuReturnFromSlotListDisplay;

typedef struct CardMenuReturnFromSlotListPayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[2];
    u8 index_07;
    u8 pad_08;
    u8 state_09;
    u8 pad_0A[2];
    s32 count_0C;
    u8 pad_10[0x1FC];
    CardMenuReturnFromSlotListDisplay *parts[16];
} CardMenuReturnFromSlotListPayload;

typedef struct CardMenuReturnFromSlotListObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuReturnFromSlotListPayload *payload_24;
} CardMenuReturnFromSlotListObject;

typedef struct CardMenuReturnFromSlotListInput {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuReturnFromSlotListInput;

typedef struct DisplayLoopState {
    int index;
} DisplayLoopState;

extern CardMenuReturnFromSlotListInput *pad_record_table[];
extern const f32 lbl_8034B644;
extern const f32 lbl_8034B648;
extern const f32 lbl_8034B650;
extern const u8 card_menu_slot_row_moves[7][6];

extern int card_menu_any_display_animating(CardMenuReturnFromSlotListObject *object);
extern void save_display_fade_create(CardMenuReturnFromSlotListObject *object, u32 mode);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern int panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id, f32 value);
extern void panel_record_start_transition(void *target, u16 duration, s16 target_id, f32 value);

void card_menu_return_from_slot_list(CardMenuReturnFromSlotListObject *object) {
    DisplayLoopState display;
    const u8 (*table)[6];

    if (card_menu_any_display_animating(object) != 0) {
        return;
    }

    if (object->payload_24->count_0C != 0) {
        object->payload_24->count_0C--;
    }

    if (object->payload_24->count_0C != 0 &&
        (pad_record_table[0]->flags_08 & 0x300) == 0) {
        return;
    }

    object->payload_24->count_0C = 0;
    save_display_fade_create(object, 1);

    panel_record_start_if_target_changed(object->payload_24->parts[1]->value_28, 6, 4,
                lbl_8034B650);
    panel_record_set_animation_state(object->payload_24->parts[1]->value_28, 0x0F, 0);

    display.index = 0;
    table = card_menu_slot_row_moves;
    for (; display.index < 7; display.index++) {
        if (display.index != object->payload_24->index_07) {
            if (object->payload_24->parts[table[display.index][0]] != 0 &&
                panel_record_start_if_target_changed(
                    object->payload_24->parts[table[display.index][0]]->value_28,
                    6, 5, lbl_8034B644) != 0) {
                panel_record_set_animation_state(
                    object->payload_24->parts[table[display.index][0]]->value_28,
                    0x0F, table[display.index][3]);
            }
        }
    }

    panel_record_start_transition(object->payload_24->parts[3]->value_28, 6, 5,
                lbl_8034B648);
    panel_record_set_animation_state(object->payload_24->parts[3]->value_28, 0x0F, 2);
    panel_record_start_transition(object->payload_24->parts[4]->value_28, 6, -1,
                lbl_8034B648);
    panel_record_set_animation_state(object->payload_24->parts[4]->value_28, 0x0F, 0);
    object->state_19 = 0x1C;
}

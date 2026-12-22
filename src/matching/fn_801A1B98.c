typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;

typedef struct CardMenuShowSlotRowsValue {
    u8 pad_00[0x08];
    f32 x_08;
    u8 pad_0C[0x04];
    f32 y_10;
} CardMenuShowSlotRowsValue;

typedef struct CardMenuShowSlotRowsPart {
    u8 pad_00[0x28];
    CardMenuShowSlotRowsValue *value_28;
} CardMenuShowSlotRowsPart;

typedef struct CardMenuShowSlotRowsPayload {
    u8 pad_00[0x06];
    u8 count_06;
    u8 selected_07;
    u8 pad_08[0x204];
    CardMenuShowSlotRowsPart *parts_20C[20];
} CardMenuShowSlotRowsPayload;

typedef struct CardMenuShowSlotRowsObject {
    u8 pad_00[0x24];
    CardMenuShowSlotRowsPayload *payload_24;
} CardMenuShowSlotRowsObject;

extern const u8 card_menu_slot_row_moves[7][6];
extern const f32 card_menu_slot_row_positions[];
extern const f32 lbl_8034B678;

extern CardMenuShowSlotRowsPart *save_display_slot_row_create(CardMenuShowSlotRowsObject *object, u8 kind);
extern void panel_record_start_transition(CardMenuShowSlotRowsValue *value, u16 a, s16 b, f32 c);
extern void panel_record_set_animation_state(CardMenuShowSlotRowsValue *value, u16 a, u16 b);

void card_menu_show_slot_rows(CardMenuShowSlotRowsObject *object, u8 mode)
{
    int offset = 4 - object->payload_24->count_06;

    if (mode == 0) {
        const f32 *position = card_menu_slot_row_positions + offset;
        int i;
        for (i = 0; i < 7; i++) {
            if (object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]] == 0) {
                object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]] = save_display_slot_row_create(object, card_menu_slot_row_moves[i][1]);
                object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28->x_08 = object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28->y_10 = position[i];
            }
            panel_record_start_transition(object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28, 6, 4, lbl_8034B678);
            panel_record_set_animation_state(object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28, 15, card_menu_slot_row_moves[i][2]);
        }
    } else {
        const f32 *position = card_menu_slot_row_positions + offset;
        int i;
        for (i = 0; i < 7; i++) {
            if (i != object->payload_24->selected_07) {
                if (object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]] == 0) {
                    object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]] = save_display_slot_row_create(object, card_menu_slot_row_moves[i][1]);
                    object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28->x_08 = object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28->y_10 = position[i];
                }
                panel_record_start_transition(object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28, 6, 4, lbl_8034B678);
                panel_record_set_animation_state(object->payload_24->parts_20C[card_menu_slot_row_moves[i][0]]->value_28, 15, card_menu_slot_row_moves[i][4]);
            }
        }
    }
}

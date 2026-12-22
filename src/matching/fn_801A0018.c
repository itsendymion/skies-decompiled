typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuWaitMessageUntilAResource {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuWaitMessageUntilAResource;

typedef struct CardMenuWaitMessageUntilAPayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[0x207];
    CardMenuWaitMessageUntilAResource *resources[16];
    u8 pad_24C[0x10];
    int slot_25C[16];
} CardMenuWaitMessageUntilAPayload;

typedef struct CardMenuWaitMessageUntilAObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuWaitMessageUntilAPayload *payload_24;
} CardMenuWaitMessageUntilAObject;

typedef struct CardMenuWaitMessageUntilAController {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuWaitMessageUntilAController;

typedef struct CardMenuWaitMessageUntilADisplayLoopState {
    int index;
} CardMenuWaitMessageUntilADisplayLoopState;

extern CardMenuWaitMessageUntilAController *pad_record_table[];
extern const u8 card_menu_slot_row_moves[7][6];
extern const f32 lbl_8034B644;
extern const f32 lbl_8034B64C;
extern const f32 lbl_8034B658;

extern void save_display_draw_blinking_cursor(void *resource);
extern int memory_card_probe_status(u8 mode);
extern void menu_sound_play(u32 index);
extern void card_menu_set_help_text(CardMenuWaitMessageUntilAObject *object, int index);
extern void save_display_fade_create(CardMenuWaitMessageUntilAObject *object, u32 mode);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern int panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id, f32 value);

void card_menu_wait_message_until_a(CardMenuWaitMessageUntilAObject *object) {
    CardMenuWaitMessageUntilADisplayLoopState display;
    const u8 (*table)[6];
    int result;

    save_display_draw_blinking_cursor(object->payload_24->resources[0]);

    if (object->payload_24->slot_25C[object->payload_24->mode_04] != 1) {
        result = memory_card_probe_status(object->payload_24->mode_04);
        if (result == 1) {
            object->payload_24->slot_25C[object->payload_24->mode_04] = result;
            menu_sound_play(3);
            card_menu_set_help_text(object, 4);
            *(u8 *)((u8 *)object->payload_24 + 0x26C) = 0;
        }
    }

    if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
        if (*(u8 *)((u8 *)object->payload_24 + 0x26C) != 0) {
            card_menu_set_help_text(object,
                        *(u8 *)((u8 *)object->payload_24 + 0x26C));
            *(u8 *)((u8 *)object->payload_24 + 0x26C) = 0;
            return;
        } else {
            if (lbl_8034B658 != *(f32 *)((u8 *)object->payload_24 + 0x18)) {
                save_display_fade_create(object, 1);
            }

            if (object->payload_24->resources[5] != 0) {
                panel_record_start_transition(object->payload_24->resources[5]->value_28, 6,
                            5, lbl_8034B64C);
                panel_record_set_animation_state(object->payload_24->resources[5]->value_28, 0x1A,
                            2);
                panel_record_start_transition(object->payload_24->resources[6]->value_28, 6,
                            5, lbl_8034B64C);
                panel_record_set_animation_state(object->payload_24->resources[6]->value_28, 0x1A,
                            0);
            }

            if (object->payload_24->resources[7] != 0) {
                display.index = 0;
                table = card_menu_slot_row_moves;
                for (; display.index < 7; display.index++) {
                    if (object->payload_24->resources[table[display.index][0]] != 0 &&
                        panel_record_start_if_target_changed(
                            object->payload_24
                                ->resources[table[display.index][0]]->value_28,
                            6, 5, lbl_8034B644) != 0) {
                        panel_record_set_animation_state(
                            object->payload_24
                                ->resources[table[display.index][0]]->value_28,
                            0x0F, table[display.index][3]);
                    }
                }
            }
        }
        object->state_19 = 0x0C;
    }
}

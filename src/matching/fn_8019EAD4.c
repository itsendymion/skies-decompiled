typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuSlotListResource {
    u8 pad_00[0x28];
    void *value_28;
} CardMenuSlotListResource;

typedef struct CardMenuSlotListPayload {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[2];
    u8 index_07;
    u8 state_08;
    u8 pad_09[0x203];
    CardMenuSlotListResource *resources[7];
    u8 pad_228[0x34];
    int slots_25c[16];
} CardMenuSlotListPayload;

typedef struct CardMenuSlotListObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0a];
    CardMenuSlotListPayload *payload_24;
} CardMenuSlotListObject;

typedef struct CardMenuSlotListController {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuSlotListController;

typedef struct DisplayLoopState {
    int index;
} DisplayLoopState;

extern CardMenuSlotListController *pad_record_table[];
extern const u8 card_menu_slot_row_moves[];
extern const f32 lbl_8034B644;
extern const f32 lbl_8034B650;
extern const f32 lbl_8034B654;

extern int card_menu_any_display_animating(CardMenuSlotListObject *object);
extern int memory_card_probe_status(u8 mode);
extern void menu_sound_play(int value);
extern void card_menu_set_help_text(CardMenuSlotListObject *object, int index);
extern void save_display_draw_blinking_cursor(void *resource);
extern int panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id, f32 value);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void save_display_fade_create(CardMenuSlotListObject *object, int mode);
extern void *save_display_create_titled_box_task(CardMenuSlotListObject *owner, u16 selector);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id, f32 value);

#define UPDATE_DISPLAY(index)                                                \
    do {                                                                     \
        if (object->payload_24->resources[card_menu_slot_row_moves[(index) * 6]] != 0 && \
            panel_record_start_if_target_changed(object->payload_24->resources[                       \
                            card_menu_slot_row_moves[(index) * 6]]->value_28,             \
                        6, 5, lbl_8034B644) != 0) {                           \
            panel_record_set_animation_state(object->payload_24->resources[                       \
                            card_menu_slot_row_moves[(index) * 6]]->value_28,             \
                        0x0F, card_menu_slot_row_moves[(index) * 6 + 3]);                 \
        }                                                                    \
    } while (0)

void card_menu_slot_list(CardMenuSlotListObject *object) {
    DisplayLoopState display;
    int result;

    if (card_menu_any_display_animating(object) != 0) {
        return;
    }

    if (object->payload_24->slots_25c[object->payload_24->mode_04] != 1 &&
        (result = memory_card_probe_status(object->payload_24->mode_04)) == 1) {
        object->payload_24->slots_25c[object->payload_24->mode_04] = result;
        menu_sound_play(3);
        card_menu_set_help_text(object, 4);
    }

    save_display_draw_blinking_cursor(object->payload_24->resources[0]);

    if ((pad_record_table[0]->flags_08 & 0x300) != 0) {
        for (display.index = 0; display.index < 7; display.index++) {
            UPDATE_DISPLAY(display.index);
        }

        save_display_fade_create(object, 1);
        panel_record_start_if_target_changed(object->payload_24->resources[1]->value_28, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload_24->resources[1]->value_28, 0x0F, 0);

        if (object->payload_24->slots_25c[object->payload_24->mode_04] == 2) {
            DisplayLoopState secondary_display;

            menu_sound_play(2);
            for (secondary_display.index = 0; secondary_display.index < 7;
                 secondary_display.index++) {
                if (secondary_display.index != object->payload_24->index_07) {
                    UPDATE_DISPLAY(secondary_display.index);
                }
            }

            object->payload_24->state_08 = 0;
            if (object->payload_24->resources[5] == 0) {
                object->payload_24->resources[5] = save_display_create_titled_box_task(object, 0);
            }
            if (object->payload_24->resources[6] == 0) {
                object->payload_24->resources[6] = save_display_create_titled_box_task(object, 1);
            }
            panel_record_start_transition(object->payload_24->resources[5]->value_28, 6, 4,
                        lbl_8034B654);
            panel_record_set_animation_state(object->payload_24->resources[5]->value_28, 0x0F, 0);
            panel_record_start_transition(object->payload_24->resources[6]->value_28, 6, 4,
                        lbl_8034B654);
            panel_record_set_animation_state(object->payload_24->resources[6]->value_28, 0x0F, 2);
            object->payload_24->state_08 = 1;
            card_menu_set_help_text(object, 0x32);
            object->state_19 = 0x18;
        } else {
            object->state_19 = 0x0C;
        }
    } else if ((pad_record_table[0]->flags_08 & 0x400) != 0) {
        object->state_19 = 0x1E;
    }
}

#undef UPDATE_DISPLAY

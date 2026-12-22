typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Resource {
    u8 pad_00[0x28];
    void *value;
} Resource;

typedef struct TableEntry {
    u8 resource;
    u8 pad_01[2];
    u8 value;
    u8 pad_04[2];
} TableEntry;

typedef struct SelectionRecord {
    u8 pad_00;
    u8 selection_mode;
    u8 pad_02[2];
    u8 current_mode;
    u8 pad_05[2];
    u8 selected;
    u8 action;
    u8 state;
    u8 pad_0A[0x16];
    int kind;
    u8 pad_24[8];
} SelectionRecord;

typedef struct SavedSelection {
    u16 first;
    u8 values[6];
    u8 pad_08[4];
} SavedSelection;

typedef struct Payload {
    SelectionRecord record;
    u8 pad_02C[0x1B4];
    int selection_resource;
    u8 pad_1E4[6];
    SavedSelection saved;
    u8 pad_1F6[0x16];
    Resource *resources[20];
    int slots[16];
} Payload;

typedef struct OwnerData {
    u8 pad_0000[0x31EC];
    int selection_resource;
} OwnerData;

typedef struct Object {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0x0A];
    Payload *payload;
    OwnerData *owner;
} Object;

typedef struct Controller {
    u8 pad_00[8];
    u32 flags;
} Controller;

typedef struct CardMenuProbeThenSlotChoiceDisplayLoopState {
    int index;
} CardMenuProbeThenSlotChoiceDisplayLoopState;

extern Controller *pad_record_table[];
extern SavedSelection save_header_selection;
extern const u8 card_menu_slot_row_moves[7][6];
extern const f32 lbl_8034B644;
extern const f32 lbl_8034B650;
extern const f32 lbl_8034B654;
extern const f32 lbl_8034B658;

extern int memory_card_probe_status(u8 mode);
extern void save_display_fade_create(Object *object, u32 mode);
extern u8 save_menu_help_message_index(u8 mode, int resource);
extern void card_menu_set_help_text(Object *object, int index);
extern void menu_sound_play(u32 index);
extern int panel_record_start_if_target_changed(void *target, u16 duration, u16 target_id, f32 value);
extern void panel_record_set_animation_state(void *target, u16 value, u16 arg2);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id, f32 value);
extern void panel_record_finish_animation(void *target);
extern void card_menu_draw_mode_sprites(Object *object);
extern void card_menu_move_slot_cursor(Object *object, u8 state);
extern Resource *save_display_create_titled_box_task(Object *object, u32 index);
extern void date_stamp_now(SavedSelection *selection);
extern int play_time_read(void);

#define REMOVE_EXTRA_RESOURCES() \
    do { \
        CardMenuProbeThenSlotChoiceDisplayLoopState remove; \
        remove.index = 0; \
        for (; remove.index < 7; remove.index++) { \
            int resource_index = remove.index + 7; \
            if (object->payload->resources[resource_index] != 0 && \
                object->payload->resources[resource_index]->value != 0) { \
                panel_record_finish_animation(object->payload->resources[resource_index]->value); \
            } \
        } \
    } while (0)

#define ANIMATE_TABLE(skip_selected) \
    do { \
        CardMenuProbeThenSlotChoiceDisplayLoopState display; \
        const u8 (*table)[6]; \
        display.index = 0; \
        table = card_menu_slot_row_moves; \
        for (; display.index < 7; display.index++) { \
            if (!(skip_selected) || \
                display.index != object->payload->record.selected) { \
                if (object->payload->resources[table[display.index][0]] != 0 && \
                    panel_record_start_if_target_changed( \
                        object->payload->resources[table[display.index][0]]->value, \
                        6, 5, lbl_8034B644) != 0) { \
                    panel_record_set_animation_state( \
                        object->payload->resources[table[display.index][0]]->value, \
                        0x0F, table[display.index][3]); \
                } \
            } \
        } \
    } while (0)

#define START_SELECTION(action_value, state_value) \
    do { \
        object->payload->record.action = (action_value); \
        card_menu_set_help_text(object, (state_value)); \
        menu_sound_play(2); \
        object->state = 0x0E; \
    } while (0)

#define ENSURE_SELECTION_RESOURCES() \
    do { \
        if (object->payload->resources[5] == 0) { \
            object->payload->resources[5] = save_display_create_titled_box_task(object, 0); \
        } \
        if (object->payload->resources[6] == 0) { \
            object->payload->resources[6] = save_display_create_titled_box_task(object, 1); \
        } \
        panel_record_start_transition(object->payload->resources[5]->value, 6, 4, \
                    lbl_8034B654); \
        panel_record_set_animation_state(object->payload->resources[5]->value, 0x0F, 0); \
        panel_record_start_transition(object->payload->resources[6]->value, 6, 4, \
                    lbl_8034B654); \
        panel_record_set_animation_state(object->payload->resources[6]->value, 0x0F, 2); \
    } while (0)

void card_menu_probe_then_slot_choice(Object *object)
{
    int result;
    u8 index;

    object->payload->slots[object->payload->record.current_mode] =
        memory_card_probe_status(object->payload->record.current_mode);

    if (object->payload->slots[object->payload->record.current_mode] != 0) {
        object->payload->record.state = 0;
        if (lbl_8034B658 != *(f32 *)((u8 *)object->payload + 0x18)) {
            save_display_fade_create(object, 1);
        }
        panel_record_start_if_target_changed(object->payload->resources[1]->value, 6, 4,
                    lbl_8034B650);
        panel_record_set_animation_state(object->payload->resources[1]->value, 0x0F, 0);
        index = save_menu_help_message_index(
            object->payload->record.current_mode,
            object->payload->slots[object->payload->record.current_mode]);
        card_menu_set_help_text(object, index);
        menu_sound_play(3);
        object->state = 0x0B;
        result = 0;
    } else {
        result = 1;
    }

    if (result != 0) {
        card_menu_draw_mode_sprites(object);

        if ((pad_record_table[0]->flags & 0x200) != 0) {
            REMOVE_EXTRA_RESOURCES();
            ANIMATE_TABLE(0);
            object->state = 0x0C;
        } else if ((pad_record_table[0]->flags & 0x100) != 0) {
            REMOVE_EXTRA_RESOURCES();

            if (object->payload->record.selection_mode == 1) {
                int kind;
                SelectionRecord *records = (SelectionRecord *)object->payload;
                kind = records[records->selected].kind;
                if (kind == 1) {
                    ANIMATE_TABLE(1);
                    menu_sound_play(2);
                    card_menu_set_help_text(object, 0x0E);
                    object->payload->record.action = 0;
                    ENSURE_SELECTION_RESOURCES();
                    object->state = 0x0E;
                } else {
                    menu_sound_play(3);
                }
            } else {
                int kind;
                int selection_resource;
                date_stamp_now(&save_header_selection);
                object->payload->saved.first = save_header_selection.first;
                object->payload->saved.values[0] = save_header_selection.values[0];
                object->payload->saved.values[1] = save_header_selection.values[1];
                object->payload->saved.values[2] = save_header_selection.values[2];
                object->payload->saved.values[3] = save_header_selection.values[3];
                object->payload->saved.values[4] = save_header_selection.values[4];
                object->payload->saved.values[5] = save_header_selection.values[5];
                selection_resource = play_time_read();
                object->payload->selection_resource = selection_resource;
                object->owner->selection_resource = selection_resource;

                {
                    SelectionRecord *records =
                        (SelectionRecord *)object->payload;
                    kind = records[records->selected].kind;
                }
                switch (kind) {
                case 0:
                    ANIMATE_TABLE(1);
                    object->payload->record.action = 0;
                    ENSURE_SELECTION_RESOURCES();
                    object->payload->record.state = 1;
                    card_menu_set_help_text(object, 6);
                    menu_sound_play(2);
                    object->state = 0x0E;
                    break;
                case 1:
                case 2:
                case 4:
                    ANIMATE_TABLE(1);
                    object->payload->record.action = 0;
                    ENSURE_SELECTION_RESOURCES();
                    object->payload->record.state = 2;
                    card_menu_set_help_text(object, 7);
                    menu_sound_play(2);
                    object->state = 0x0E;
                    break;
                case 3:
                    menu_sound_play(3);
                    break;
                }
            }
        } else if ((pad_record_table[0]->flags & 0x400) != 0) {
            object->state = 0x1E;
        } else {
            card_menu_move_slot_cursor(object, 0x0A);
        }
    }
}

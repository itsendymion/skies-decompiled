typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef float f32;

typedef struct Record {
    f32 origin;
    f32 x;
    f32 y;
} Record;

typedef struct Resource {
    u8 pad_00[0x28];
    Record *record;
} Resource;

typedef struct Slot {
    int status;
    u8 pad_04[0x28];
} Slot;

typedef struct State {
    u8 command;
    u8 mode;
    u8 state;
    u8 previous;
    u8 pending;
    u8 selection;
    u8 first;
    u8 absolute;
    u8 pad_08[0x18];
    Slot slots[7];
    u8 pad_154[0xD4];
    Resource *resources[7];
} State;

typedef struct Task {
    u8 pad_00[0x19];
    u8 mode;
    u8 pad_1A[0xA];
    State *state;
} Task;

extern const f32 lbl_8034B674;

extern int menu_input_fires(int controller, int input);
extern void *menu_sound_play(s16 index);
/* Caller-side prototypes as retail compiles them: the target id is passed
 * sign-extended (-1) and the action unmasked; the callees read the low bits. */
extern void panel_record_start_y_move(Record *record, u16 duration, s16 target_id, f32 target);
extern void panel_record_set_animation_state(Record *record, s16 frames, s16 mode);
extern void card_menu_set_help_text(Task *task, int action);

/* Shift the seven visible rows down by one row height. */
static inline void scroll_rows_up(Task *task)
{
    int i;

    for (i = 0; i < 7; ++i) {
        Record *record = task->state->resources[i]->record;

        panel_record_start_y_move(record, 6, -1, lbl_8034B674 + record->y);
        panel_record_set_animation_state(task->state->resources[i]->record, 15, 0);
    }
}

/* Shift the seven visible rows up by one row height. */
static inline void scroll_rows_down(Task *task)
{
    int i;

    for (i = 0; i < 7; ++i) {
        Record *record = task->state->resources[i]->record;

        panel_record_start_y_move(record, 6, -1, record->y - lbl_8034B674);
        panel_record_set_animation_state(task->state->resources[i]->record, 15, 0);
    }
}

void card_menu_move_slot_cursor(Task *task, u8 mode)
{
    int action;

    if (menu_input_fires(0, 4)) {
        if (task->state->selection == 0) {
            if (task->state->first != 0) {
                --task->state->first;
                scroll_rows_up(task);
                menu_sound_play(4);
                task->mode = mode;
            }
        } else {
            menu_sound_play(4);
            --task->state->selection;
        }
    } else if (menu_input_fires(0, 5)) {
        if (task->state->selection == 2) {
            if (task->state->first != 4) {
                ++task->state->first;
                scroll_rows_down(task);
                menu_sound_play(4);
                task->mode = mode;
            }
        } else {
            menu_sound_play(4);
            ++task->state->selection;
        }
    }

    task->state->absolute = task->state->selection + task->state->first;
    if (task->state->mode == 1) {
        switch (task->state->slots[task->state->absolute].status) {
        case 2:
        case 4:
            action = 13;
            break;
        default:
            action = 12;
            break;
        }
    } else {
        action = 5;
    }
    card_menu_set_help_text(task, action);
}

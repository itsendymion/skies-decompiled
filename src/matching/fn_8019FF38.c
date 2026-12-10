typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct DisplayTarget {
    u8 pad_00[0x28];
    void *value;
} DisplayTarget;

typedef struct ChildState {
    u8 pad_00[4];
    u8 mode;
    u8 pad_05[0x213];
    DisplayTarget *primary;
    DisplayTarget *display;
} ChildState;

typedef struct Actor {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    ChildState *child;
} Actor;

extern const f32 lbl_8034B654;
extern const f32 lbl_8034B664;
extern void panel_record_set_animation_state(void *target, u16 value, short arg2);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id, f32 value);
extern void panel_record_start_y_move(void *target, int duration, int target_id, f32 value);

void card_menu_move_displays_by_channel(Actor *actor) {
    ChildState *child = actor->child;

    if (child->mode < 2) {
        if (child->mode == 0) {
            panel_record_start_transition(child->display->value, 6, 5, lbl_8034B654);
            panel_record_set_animation_state(actor->child->display->value, 0xF, 0);
        } else {
            panel_record_start_transition(child->primary->value, 6, 5, lbl_8034B654);
            panel_record_set_animation_state(actor->child->primary->value, 0xF, 3);
            panel_record_start_y_move(actor->child->display->value, 3, -1, lbl_8034B664);
            panel_record_set_animation_state(actor->child->display->value, 0xF, 0);
        }
        actor->state = 0xD;
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct DisplayTarget {
    u8 pad_00[0x28];
    void *value_28;
} DisplayTarget;

typedef struct ChildState {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[3];
    u8 state_08;
    u8 pad_09[0x217];
    DisplayTarget *first_220;
    DisplayTarget *second_224;
    u8 pad_228[0x34];
    int slot_25c[16];
} ChildState;

typedef struct Actor {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0a];
    ChildState *child_24;
} Actor;

typedef struct InputState {
    u8 pad_00[8];
    u32 flags_08;
} InputState;

extern InputState *pad_record_table[];
extern const f32 lbl_8034B64C;

extern int memory_card_probe_status(u8 mode);
extern void card_menu_set_help_text(Actor *actor, u8 index);
extern int card_menu_any_display_animating(Actor *actor);
extern void card_menu_finish_animations(Actor *actor);
extern void menu_sound_play(int value);
extern void panel_record_set_animation_state(void *target, u16 value, short arg2);
extern void panel_record_start_transition(void *target, u16 duration, u16 target_id,
                        f32 value);

void card_menu_open_question_handler(Actor *actor) {
    int result;
    int value;

    result = memory_card_probe_status(actor->child_24->mode_04);
    if (result == 1) {
        actor->child_24->slot_25c[actor->child_24->mode_04] = result;
        panel_record_start_transition(actor->child_24->first_220->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(actor->child_24->first_220->value_28, 0x1A, 2);
        panel_record_start_transition(actor->child_24->second_224->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(actor->child_24->second_224->value_28, 0x1A, 0);
        menu_sound_play(3);
        card_menu_set_help_text(actor, 4);
        actor->state_19 = 0x17;
        return;
    }

    if (card_menu_any_display_animating(actor) != 0 &&
        (pad_record_table[0]->flags_08 & 0x100) == 0) {
        return;
    }

    card_menu_finish_animations(actor);

    value = 0x14;
    if (actor->child_24->state_08 == 0) {
        value = 0x15;
    }
    panel_record_set_animation_state(actor->child_24->first_220->value_28, value, 0);

    value = 0x14;
    if (actor->child_24->state_08 == 1) {
        value = 0x15;
    }
    panel_record_set_animation_state(actor->child_24->second_224->value_28, value, 0);
    actor->state_19 = 0x19;
}

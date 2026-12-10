typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct DisplayResource {
    u8 pad_00[0x28];
    void *value_28;
} DisplayResource;

typedef struct ActorState {
    u8 pad_00[4];
    u8 mode_04;
    u8 pad_05[3];
    u8 toggle_08;
    u8 pad_09[0x217];
    DisplayResource *first_display_220;
    DisplayResource *second_display_224;
    u8 pad_228[0x34];
    int slots_25c[16];
} ActorState;

typedef struct Actor {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0a];
    ActorState *child_24;
} Actor;

typedef struct InputState {
    u8 pad_00[8];
    u32 flags_08;
} InputState;

extern InputState *pad_record_table[];
extern const f32 lbl_8034B64C;

extern int memory_card_probe_status(u8 mode);
extern void memory_card_reset_format_state(void);
extern void save_display_fade_create(Actor *actor, int value);
extern void card_menu_set_help_text(Actor *actor, int state);
extern int menu_sound_play(int value);
extern int menu_input_fires(int group, int value);
extern void panel_record_set_animation_state(void *display, u16 value, u16 mode);
extern void panel_record_start_transition(void *display, u16 value, u16 mode, f32 duration);

void card_menu_format_question(Actor *actor)
{
    int done = 0;
    int result = memory_card_probe_status(actor->child_24->mode_04);

    if (result == 1) {
        actor->child_24->slots_25c[actor->child_24->mode_04] = result;
        panel_record_start_transition(actor->child_24->first_display_220->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(actor->child_24->first_display_220->value_28, 0x1A, 2);
        panel_record_start_transition(actor->child_24->second_display_224->value_28, 6, 5,
                    lbl_8034B64C);
        panel_record_set_animation_state(actor->child_24->second_display_224->value_28, 0x1A, 0);
        menu_sound_play(3);
        card_menu_set_help_text(actor, 4);
        actor->state_19 = 0x17;
        return;
    }

    if (menu_input_fires(0, 4) != 0 || menu_input_fires(0, 5) != 0) {
        {
            ActorState *child = actor->child_24;

            result = 0x14;
            child->toggle_08++;
            actor->child_24->toggle_08 &= 1;
            child = actor->child_24;
            if (child->toggle_08 == 0) {
                result = 0x15;
            }
            panel_record_set_animation_state(child->first_display_220->value_28, result, 0);
        }

        result = 0x14;
        if (actor->child_24->toggle_08 == 1) {
            result = 0x15;
        }
        panel_record_set_animation_state(actor->child_24->second_display_224->value_28, result, 0);
        menu_sound_play(4);
    } else {
        if (pad_record_table[0]->flags_08 & 0x200) {
            done = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            panel_record_start_transition(actor->child_24->first_display_220->value_28, 6, 5,
                        lbl_8034B64C);
            panel_record_set_animation_state(actor->child_24->first_display_220->value_28, 0x1A, 2);
            panel_record_start_transition(actor->child_24->second_display_224->value_28, 6, 5,
                        lbl_8034B64C);
            panel_record_set_animation_state(actor->child_24->second_display_224->value_28, 0x1A, 0);
            menu_sound_play(2);
            if (actor->child_24->toggle_08 == 0) {
                memory_card_reset_format_state();
                save_display_fade_create(actor, 0);
                card_menu_set_help_text(actor, 0x16);
                actor->state_19 = 0x1A;
                return;
            }
            done = 1;
        }
    }

    if (done != 0) {
        actor->state_19 = 0x0C;
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DisplayTarget {
    u8 pad_00[0x28];
    void *value;
} DisplayTarget;

typedef struct ChildState {
    u8 pad_00[8];
    u8 mode;
    u8 pad_09[0x217];
    DisplayTarget *first;
    DisplayTarget *second;
} ChildState;

typedef struct Actor {
    u8 pad_00[0x19];
    u8 state;
    u8 pad_1A[0xA];
    ChildState *child;
} Actor;

typedef struct InputState {
    u8 pad_00[8];
    u32 flags;
} InputState;

extern InputState *pad_record_table[];
extern int card_menu_any_display_animating(Actor *actor);
extern void card_menu_finish_animations(Actor *actor);
extern void panel_record_set_animation_state(void *target, u16 value, short arg2);

void card_menu_open_question(Actor *actor) {
    int value;

    if (card_menu_any_display_animating(actor) == 0 || (pad_record_table[0]->flags & 0x100) != 0) {
        card_menu_finish_animations(actor);

        value = 0x14;
        if (actor->child->mode == 0) {
            value = 0x15;
        }
        panel_record_set_animation_state(actor->child->first->value, value, 0);

        value = 0x14;
        if (actor->child->mode == 1) {
            value = 0x15;
        }
        panel_record_set_animation_state(actor->child->second->value, value, 0);
        actor->state = 0xF;
    }
}

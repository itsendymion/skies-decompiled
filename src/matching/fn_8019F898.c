typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ChildState {
    u8 pad_00;
    u8 mode;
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
extern void card_menu_close_display(Actor *actor, int slot);
extern void card_menu_set_help_text(Actor *actor, u8 action);

void card_menu_state_close_lists_then_choose(Actor *actor) {
    if (card_menu_any_display_animating(actor) == 0 || (pad_record_table[0]->flags & 0x200) != 0) {
        card_menu_finish_animations(actor);
        card_menu_close_display(actor, 5);
        card_menu_close_display(actor, 6);
        card_menu_set_help_text(actor, actor->child->mode == 1 ? 12 : 5);
        actor->state = 8;
    }
}

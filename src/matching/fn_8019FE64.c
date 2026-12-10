typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DisplayTarget DisplayTarget;

typedef struct ChildState {
    u8 pad_00[0x218];
    DisplayTarget *primary;
    DisplayTarget *display;
    DisplayTarget *first_pair;
    DisplayTarget *second_pair;
    DisplayTarget *sequence;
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
extern void card_menu_close_display(Actor *actor, u16 slot);

void card_menu_close_question(Actor *actor) {
    int update = 0;
    int slot;

    if (card_menu_any_display_animating(actor) == 0) {
        update = 1;
    } else if ((pad_record_table[0]->flags & 0x100) != 0) {
        card_menu_finish_animations(actor);
        update = 1;
    }

    if (update != 0) {
        if (actor->child->first_pair != 0) {
            card_menu_close_display(actor, 5);
            card_menu_close_display(actor, 6);
        }

        if (actor->child->sequence != 0) {
            for (slot = 0; slot < 7; slot++) {
                card_menu_close_display(actor, slot + 7);
            }
        }
        actor->state = 4;
    }
}

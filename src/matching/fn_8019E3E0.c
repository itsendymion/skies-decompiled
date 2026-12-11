typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardMenuStateWaitDisplaysState {
    u8 pad0[0x19];
    u8 state;
} CardMenuStateWaitDisplaysState;

typedef struct ControllerRow {
    u8 pad0[0x8];
    u32 flags_8;
} ControllerRow;

extern ControllerRow* pad_record_table[];

struct Fn801A6554Owner;
extern int card_menu_any_display_animating(struct Fn801A6554Owner *owner);
extern void card_menu_finish_animations(CardMenuStateWaitDisplaysState*);

void card_menu_state_wait_displays(CardMenuStateWaitDisplaysState* state) {
    if (card_menu_any_display_animating((struct Fn801A6554Owner *)state) == 0) {
        state->state = 0x1E;
        return;
    }

    if (pad_record_table[0]->flags_8 & 0x200) {
        card_menu_finish_animations(state);
        state->state = 0x1E;
    }
}

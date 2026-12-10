typedef unsigned char u8;
typedef unsigned int u32;

typedef struct State8019E3E0 {
    u8 pad0[0x19];
    u8 state;
} State8019E3E0;

typedef struct ControllerRow {
    u8 pad0[0x8];
    u32 flags_8;
} ControllerRow;

extern ControllerRow* pad_record_table[];

struct Fn801A6554Owner;
extern int card_menu_any_display_animating(struct Fn801A6554Owner *owner);
extern void card_menu_finish_animations(State8019E3E0*);

void card_menu_state_wait_displays(State8019E3E0* state) {
    if (card_menu_any_display_animating((struct Fn801A6554Owner *)state) == 0) {
        state->state = 0x1E;
        return;
    }

    if (pad_record_table[0]->flags_8 & 0x200) {
        card_menu_finish_animations(state);
        state->state = 0x1E;
    }
}

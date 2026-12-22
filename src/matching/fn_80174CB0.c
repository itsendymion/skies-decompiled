typedef unsigned char u8;
typedef signed char s8;

extern void *field_menu_root;
extern void *menu_pad_index;

extern void three_slot_page_slide_member_window(s8 value, int mode);
extern int field_menu_any_node_box_busy(void);
extern void three_slot_page_setup_stat_column(void);
extern int menu_input_fires(void *table, int value);
extern void field_menu_release_node_boxes(void);

static inline void *Fn80174CB0State(void) {
    u8 *root = (u8 *)field_menu_root;
    u8 *holder = *(u8 **)(root + 0x24);
    return *(void **)holder;
}

static inline int Fn80174CB0Phase(void *state) {
    return *(int *)((u8 *)state + 0x70);
}

static inline int Fn80174CB0Selector(void *state) {
    return *(int *)((u8 *)state + 0x44);
}

static inline void Fn80174CB0SetPhase(void *state, int value) {
    *(int *)((u8 *)state + 0x70) = value;
}

static inline void Fn80174CB0SetCompanion(void *state, int value) {
    *(int *)((u8 *)state + 0x6C) = value;
}

void three_slot_page_member_window_transition(void) {
    void *state = Fn80174CB0State();

    switch (Fn80174CB0Phase(state)) {
    case 0:
        three_slot_page_slide_member_window((s8)Fn80174CB0Selector(state), 1);
        Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            three_slot_page_setup_stat_column();
            Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            three_slot_page_setup_stat_column();
            Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        }
        break;
    case 2:
        three_slot_page_slide_member_window((s8)Fn80174CB0Selector(state), 0);
        Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            Fn80174CB0SetPhase(state, Fn80174CB0Phase(state) + 1);
        }
        break;
    case 4:
        Fn80174CB0SetPhase(state, 0);
        Fn80174CB0SetCompanion(state, 2);
        break;
    }
}

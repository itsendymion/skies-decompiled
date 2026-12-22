typedef unsigned char u8;
typedef signed char s8;

extern void *field_menu_root;
extern void *menu_pad_index;

extern void character_screen_slide_in_page(s8 value, int mode);
extern int field_menu_any_node_box_busy(void);
extern void character_screen_show_member(void);
extern int menu_input_fires(void *table, int value);
extern void field_menu_release_node_boxes(void);

static inline void *Fn80170450State(void) {
    u8 *root = (u8 *)field_menu_root;
    u8 *holder = *(u8 **)(root + 0x24);
    return *(void **)holder;
}

static inline int Fn80170450Phase(void *state) {
    return *(int *)((u8 *)state + 0x70);
}

static inline int Fn80170450Selector(void *state) {
    return *(int *)((u8 *)state + 0x44);
}

static inline void Fn80170450SetPhase(void *state, int value) {
    *(int *)((u8 *)state + 0x70) = value;
}

static inline void Fn80170450SetCompanion(void *state, int value) {
    *(int *)((u8 *)state + 0x6C) = value;
}

void character_screen_switch_character(void) {
    void *state = Fn80170450State();

    switch (Fn80170450Phase(state)) {
    case 0:
        character_screen_slide_in_page((s8)Fn80170450Selector(state), 1);
        Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            character_screen_show_member();
            Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            character_screen_show_member();
            Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        }
        break;
    case 2:
        character_screen_slide_in_page((s8)Fn80170450Selector(state), 0);
        Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            Fn80170450SetPhase(state, Fn80170450Phase(state) + 1);
        }
        break;
    case 4:
        Fn80170450SetPhase(state, 0);
        Fn80170450SetCompanion(state, 2);
        break;
    }
}

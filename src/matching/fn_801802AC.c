typedef unsigned char u8;
typedef signed char s8;

extern void *field_menu_root;
extern void *menu_pad_index;

extern void moonberry_screen_slide_list(s8 value, int mode);
extern int field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern int menu_input_fires(void *table, int value);
extern void moonberry_screen_refresh_for_member(void);

static inline void *Fn801802ACState(void) {
    u8 *root = (u8 *)field_menu_root;
    u8 *holder = *(u8 **)(root + 0x24);
    return *(void **)holder;
}

static inline int Fn801802ACPhase(void *state) {
    return *(int *)((u8 *)state + 0x70);
}

static inline s8 Fn801802ACSelector(void *state) {
    return (s8)*(int *)((u8 *)state + 0x44);
}

static inline void Fn801802ACSetPhase(void *state, int value) {
    *(int *)((u8 *)state + 0x70) = value;
}

static inline void Fn801802ACSetCompanion(void *state, int value) {
    *(int *)((u8 *)state + 0x6C) = value;
}

void moonberry_screen_run_exchange_slide(void) {
    void *state = Fn801802ACState();

    switch (Fn801802ACPhase(state)) {
    case 0:
        moonberry_screen_slide_list(Fn801802ACSelector(state), 1);
        Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            moonberry_screen_refresh_for_member();
            Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            moonberry_screen_refresh_for_member();
            Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        }
        break;
    case 2:
        moonberry_screen_slide_list(Fn801802ACSelector(state), 0);
        Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            Fn801802ACSetPhase(state, Fn801802ACPhase(state) + 1);
        }
        break;
    case 4:
        Fn801802ACSetPhase(state, 0);
        Fn801802ACSetCompanion(state, 2);
        break;
    }
}

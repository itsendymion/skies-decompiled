typedef unsigned char u8;
typedef signed char s8;

extern void *field_menu_root;
extern void *menu_pad_index;

extern void command_column_animate_page(s8 value, int mode);
extern int field_menu_any_node_box_busy(void);
extern void command_column_rebuild_page(void);
extern int menu_input_fires(void *table, int value);
extern void field_menu_release_node_boxes(void);

static inline void *Fn80178A60State(void) {
    u8 *root = (u8 *)field_menu_root;
    u8 *holder = *(u8 **)(root + 0x24);
    return *(void **)holder;
}

static inline int Fn80178A60Phase(void *state) {
    return *(int *)((u8 *)state + 0x70);
}

static inline int Fn80178A60Selector(void *state) {
    return *(int *)((u8 *)state + 0x44);
}

static inline void Fn80178A60SetPhase(void *state, int value) {
    *(int *)((u8 *)state + 0x70) = value;
}

static inline void Fn80178A60SetCompanion(void *state, int value) {
    *(int *)((u8 *)state + 0x6C) = value;
}

void command_column_run_page_switch(void) {
    void *state = Fn80178A60State();

    switch (Fn80178A60Phase(state)) {
    case 0:
        command_column_animate_page((s8)Fn80178A60Selector(state), 1);
        Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        break;
    case 1:
        if (field_menu_any_node_box_busy() == 0) {
            command_column_rebuild_page();
            Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            command_column_rebuild_page();
            Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        }
        break;
    case 2:
        command_column_animate_page((s8)Fn80178A60Selector(state), 0);
        Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        } else if (menu_input_fires(menu_pad_index, 17) ||
                   menu_input_fires(menu_pad_index, 16)) {
            field_menu_release_node_boxes();
            Fn80178A60SetPhase(state, Fn80178A60Phase(state) + 1);
        }
        break;
    case 4:
        Fn80178A60SetPhase(state, 0);
        Fn80178A60SetCompanion(state, 2);
        break;
    }
}

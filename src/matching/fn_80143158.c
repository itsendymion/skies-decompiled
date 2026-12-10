typedef struct SharedState {
    char pad_00[0x0C];
    int field_0C;
} SharedState;

extern SharedState ship_battle_menu;
extern int ship_menu_published_second;
extern int ship_menu_published_first;
extern int ship_menu_selection_second;
extern int ship_menu_selection_first;
extern int ship_party_menu_caller;
extern void ship_menu_record_reset(void);

void ship_party_menu_reset(void) {
    ship_party_menu_caller = 0;
    ship_menu_selection_first = -1;
    ship_battle_menu.field_0C = 0;
    ship_menu_selection_second = -1;
    ship_menu_published_first = -1;
    ship_menu_published_second = -1;
    ship_menu_record_reset();
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern void ship_battle_list_set_flag_31(s32 value);
extern void ship_battle_list_set_header_cursor(s32 value);
extern void ship_battle_list_set_highlighted_row(s32 value);
extern void ship_battle_list_set_selected_tab(s32 value);
extern void ship_battle_list_set_sprite_mask(s32 value);
extern void ship_battle_list_set_kind(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern s32 ship_item_lists_available_flags(void);
extern void ship_item_menu_build_rows(s32 arg0, s32 arg1, void *arg2);

void ship_item_menu_publish(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    ship_battle_list_set_kind(1);
    ship_battle_list_set_highlighted_row((s8)arg2);
    ship_battle_list_set_sprite_mask((s16)ship_item_lists_available_flags());
    ship_battle_list_set_selected_tab((s8)(arg0 + 6));
    ship_battle_list_set_header_cursor((s8)((unsigned int)arg2 >> 31));
    ship_battle_list_set_flag_31((s8)(1 ^ ((unsigned int)arg2 >> 31)));
    ship_item_menu_build_rows(arg0, arg1, arg3);
    ship_battle_list_set_hidden(0);
}

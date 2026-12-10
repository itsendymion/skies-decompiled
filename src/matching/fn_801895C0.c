typedef unsigned int u32;
typedef struct Pair { float first_00; float second_04; } Pair;
typedef struct State {
    float field_00, field_04; u32 field_08, field_0C;
    float field_10, field_14, field_18, field_1C;
    u32* field_20; Pair* field_24; char pad_28[0x1C]; u32 field_44;
} State;
extern const float lbl_8034B31C, lbl_8034B320, lbl_8034B334;
extern const float lbl_8034B338, lbl_8034B33C;
extern void* field_menu_sprites2;
extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
void command_list_setup_two_entry_state(void* unused, State* state, float value) {
    state->field_00=lbl_8034B334; state->field_04=lbl_8034B31C;
    state->field_10=lbl_8034B320; state->field_14=value;
    state->field_18=lbl_8034B320; state->field_1C=lbl_8034B31C;
    state->field_08=0; state->field_0C=0;
    menu_draw_state_allocate_layers(state,2,0,0);
    state->field_20[0]=sprite_file_find_group(field_menu_sprites2,0x22);
    state->field_24[0].first_00=lbl_8034B31C;
    state->field_24[0].second_04=lbl_8034B338;
    state->field_20[1]=sprite_file_find_group(field_menu_sprites2,0x3B);
    state->field_24[1].first_00=lbl_8034B33C;
    state->field_24[1].second_04=lbl_8034B338;
    state->field_44=0;
}

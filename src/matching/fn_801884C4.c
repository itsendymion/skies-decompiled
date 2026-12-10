typedef unsigned int u32;
typedef struct Pair { float first_00; float second_04; } Pair;
typedef struct State {
    float field_00, field_04; u32 field_08, field_0C;
    float field_10, field_14, field_18, field_1C;
    u32* field_20; Pair* field_24; char pad_28[4];
    u32* field_2C; Pair* field_30; char pad_34[0x10]; u32 field_44;
} State;
extern const float lbl_8034B2E8, lbl_8034B300, lbl_8034B304;
extern void* field_menu_sprites0; extern void* field_menu_sprites2;
extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
void command_row_setup_marker_state(State* state) {
    state->field_00=lbl_8034B300; state->field_04=lbl_8034B304;
    state->field_10=lbl_8034B2E8; state->field_14=lbl_8034B304;
    state->field_18=lbl_8034B2E8; state->field_1C=lbl_8034B304;
    state->field_08=0; state->field_0C=0;
    menu_draw_state_allocate_layers(state,1,0,1);
    *state->field_20=sprite_file_find_group(field_menu_sprites2,0x0A);
    state->field_24->first_00=lbl_8034B304; state->field_24->second_04=lbl_8034B304;
    *state->field_2C=sprite_file_find_group(field_menu_sprites0,2);
    state->field_30->first_00=lbl_8034B304; state->field_30->second_04=lbl_8034B304;
    state->field_44=sprite_file_find_group(field_menu_sprites2,1);
}

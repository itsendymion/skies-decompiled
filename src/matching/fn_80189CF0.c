typedef unsigned int u32;
typedef struct Pair { float first_00; float second_04; } Pair;
typedef struct State {
    float field_00, field_04; u32 field_08, field_0C;
    float field_10, field_14, field_18, field_1C;
    u32* field_20; Pair* field_24; char pad_28[4];
    u32* field_2C; Pair* field_30; char pad_34[0x10]; u32 field_44;
} State;
extern const float lbl_8034B354, lbl_8034B358, lbl_8034B35C;
extern void* field_menu_sprites0; extern void* field_menu_sprites2;
extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
void help_text_setup_two_layer_state(State* state) {
    state->field_00=lbl_8034B354; state->field_04=lbl_8034B358;
    state->field_10=lbl_8034B35C; state->field_14=lbl_8034B358;
    state->field_18=lbl_8034B35C; state->field_1C=lbl_8034B358;
    state->field_08=0; state->field_0C=0;
    menu_draw_state_allocate_layers(state,1,0,1);
    *state->field_20=sprite_file_find_group(field_menu_sprites2,0x27);
    state->field_24->first_00=lbl_8034B358; state->field_24->second_04=lbl_8034B358;
    *state->field_2C=sprite_file_find_group(field_menu_sprites0,4);
    state->field_30->first_00=lbl_8034B358; state->field_30->second_04=lbl_8034B358;
    state->field_44=0;
}

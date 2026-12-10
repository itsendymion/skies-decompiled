typedef unsigned int u32;

typedef struct Pair {
    float first_00;
    float second_04;
} Pair;

typedef struct State {
    float field_00;
    float field_04;
    u32 field_08;
    u32 field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32* field_20;
    Pair* field_24;
    char pad_28[4];
    u32* field_2C;
    Pair* field_30;
    char pad_34[0x10];
    u32 field_44;
} State;

extern const float lbl_8034B580;
extern const float lbl_8034B584;
extern const float lbl_8034B59C;
extern const float lbl_8034B5A0;
extern const float lbl_8034B5A4;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
extern void menu_draw_state_set_layer_entry(State*, int, u32, int, int, int);

void sequence_panel_setup_state_by_mode(State* state, int mode) {
    state->field_00 = lbl_8034B59C;
    state->field_04 = lbl_8034B580;
    state->field_10 = lbl_8034B584;
    state->field_14 = lbl_8034B580;
    state->field_18 = lbl_8034B584;
    state->field_1C = lbl_8034B580;
    state->field_08 = 0;
    state->field_0C = 0;

    switch (mode) {
    case 0:
    case 1:
        menu_draw_state_allocate_layers(state, 1, 1, 1);
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x4E), 0, 0, 2);
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x68);
        state->field_24[0].first_00 = lbl_8034B580;
        state->field_24[0].second_04 = lbl_8034B580;
        *state->field_2C = sprite_file_find_group(field_menu_sprites0, 0x0B);
        state->field_30->first_00 = lbl_8034B580;
        state->field_30->second_04 = lbl_8034B580;
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 0x6A);
        break;
    case 2:
        menu_draw_state_allocate_layers(state, 2, 0, 1);
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x20);
        state->field_24[0].first_00 = lbl_8034B580;
        state->field_24[0].second_04 = lbl_8034B5A0;
        state->field_20[1] = sprite_file_find_group(field_menu_sprites2, 0x1F);
        state->field_24[1].first_00 = lbl_8034B580;
        state->field_24[1].second_04 = lbl_8034B5A4;
        *state->field_2C = sprite_file_find_group(field_menu_sprites0, 0x0C);
        state->field_30->first_00 = lbl_8034B580;
        state->field_30->second_04 = lbl_8034B580;
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 0x6B);
        break;
    }
}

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

extern const float lbl_8034B45C;
extern const float lbl_8034B460;
extern const float lbl_8034B464;
extern const float lbl_8034B468;
extern const float lbl_8034B46C;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
extern void menu_draw_state_set_layer_entry(State*, int, u32, int, int, int);

void ship_status_setup_line_state(State* state) {
    state->field_00 = lbl_8034B464;
    state->field_04 = lbl_8034B45C;
    state->field_10 = lbl_8034B460;
    state->field_14 = lbl_8034B45C;
    state->field_18 = lbl_8034B460;
    state->field_1C = lbl_8034B45C;
    state->field_08 = 0;
    state->field_0C = 0;
    menu_draw_state_allocate_layers(state, 2, 1, 1);

    menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 2), 0x55, 0x1E, 2);

    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 1);
    state->field_30->first_00 = lbl_8034B45C;
    state->field_30->second_04 = lbl_8034B45C;
    state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 8);
    state->field_24[0].first_00 = lbl_8034B45C;
    state->field_24[0].second_04 = lbl_8034B45C;
    state->field_20[1] = sprite_file_find_group(field_menu_sprites2, 0x1E);
    state->field_24[1].first_00 = lbl_8034B468;
    state->field_24[1].second_04 = lbl_8034B46C;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
}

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

extern const float lbl_8034B458;
extern const float lbl_8034B45C;
extern const float lbl_8034B460;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
extern void menu_draw_state_set_layer_entry(State*, int, u32, int, int, int);

void ship_status_setup_state_by_mode(State* state, u32 mode)
{
    state->field_00 = lbl_8034B458;
    state->field_04 = lbl_8034B45C;
    state->field_10 = lbl_8034B460;
    state->field_14 = lbl_8034B45C;
    state->field_18 = lbl_8034B460;
    state->field_1C = lbl_8034B45C;
    state->field_08 = 0;
    state->field_0C = 0;
    menu_draw_state_allocate_layers(state, 1, 1, 1);

    switch (mode) {
    case 1:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x58), 6, 0x1E, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    case 2:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    case 3:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x58), 6, 0x1E, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
        break;
    case 4:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
        break;
    case 15:
    case 16:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    case 5:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x3B), 6, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    case 6:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x3B), 6, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
        break;
    case 7:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x3B), 0x12, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
        break;
    case 8:
    case 13:
    case 14:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 4), 6, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
        break;
    case 9:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x3B), 6, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    case 10:
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x3B), 6, 6, 2);
        state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
        break;
    }

    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 2);
    state->field_30->first_00 = lbl_8034B45C;
    state->field_30->second_04 = lbl_8034B45C;
    state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x0A);
    state->field_24[0].first_00 = lbl_8034B45C;
    state->field_24[0].second_04 = lbl_8034B45C;
}

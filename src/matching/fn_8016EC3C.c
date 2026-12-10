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
    char pad_34[4];
    u32* field_38;
    Pair* field_3C;
    u32 field_40;
    u32 field_44;
} State;

extern const float lbl_8034ACD8;
extern const float lbl_8034ACDC;
extern const float lbl_8034ACE0;
extern const float lbl_8034ACE4;
extern const float lbl_8034ACE8;
extern const float lbl_8034ACEC;
extern const float lbl_8034ACF0;
extern const float lbl_8034ACF4;
extern const float lbl_8034ACF8;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);

void party_panel_setup_typed_state(State* state, signed char type, float value,
                 signed char layout_index) {
    u32 second_payload;

    state->field_00 = lbl_8034ACDC * (float)layout_index + lbl_8034ACD8;
    state->field_04 = lbl_8034ACE0;
    state->field_10 = lbl_8034ACE4;
    state->field_14 = value;
    state->field_18 = lbl_8034ACE8;
    state->field_1C = lbl_8034ACE0;
    state->field_08 = 0;
    state->field_0C = 0;
    menu_draw_state_allocate_layers(state, 2, 1, 1);

    state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 7);
    state->field_24[0].first_00 = lbl_8034ACE0;
    state->field_24[0].second_04 = lbl_8034ACE0;

    switch (type) {
    case 0:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0B);
        break;
    case 1:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0C);
        break;
    case 2:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0D);
        break;
    case 3:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0E);
        break;
    case 4:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0F);
        break;
    case 5:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x10);
        break;
    default:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x0B);
        break;
    }

    state->field_20[1] = second_payload;
    state->field_24[1].first_00 = lbl_8034ACEC;
    state->field_24[1].second_04 = lbl_8034ACF0;
    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 1);
    state->field_30->first_00 = lbl_8034ACE0;
    state->field_30->second_04 = lbl_8034ACE0;
    *state->field_38 = sprite_file_find_group(field_menu_sprites3, 0);
    state->field_3C->first_00 = lbl_8034ACF4;
    state->field_3C->second_04 = lbl_8034ACF8;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
}

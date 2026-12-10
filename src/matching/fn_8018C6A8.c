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

typedef struct Owner {
    char pad_00[0x74];
    State state_74;
} Owner;

extern const float lbl_8034B3C0;
extern const float lbl_8034B3E8;
extern const float lbl_8034B3EC;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
extern void menu_draw_state_set_layer_entry(State*, int, u32, int, int, int);

void status_panel_setup_seven_slot_state(Owner* owner, float value) {
    State* state = &owner->state_74;

    state->field_00 = lbl_8034B3EC;
    state->field_04 = lbl_8034B3C0;
    state->field_10 = lbl_8034B3E8;
    state->field_14 = value;
    state->field_18 = lbl_8034B3E8;
    state->field_1C = lbl_8034B3C0;
    state->field_08 = 0;
    state->field_0C = 0;
    menu_draw_state_allocate_layers(state, 1, 8, 1);

    menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
    menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x10), 0x10, 6, 2);
    menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x11), 0x58, 6, 2);
    menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x12), 0xA0, 6, 2);
    menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x13), 0xE8, 6, 2);
    menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x14), 0x10, 0x1E, 2);
    menu_draw_state_set_layer_entry(state, 5, sprite_file_find_group(field_menu_sprites3, 0x15), 0x58, 0x1E, 2);
    menu_draw_state_set_layer_entry(state, 6, sprite_file_find_group(field_menu_sprites3, 0x16), 0xA0, 0x1E, 2);
    menu_draw_state_set_layer_entry(state, 7, sprite_file_find_group(field_menu_sprites3, 0x35), 6, 6, 2);

    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 2);
    state->field_30->first_00 = lbl_8034B3C0;
    state->field_30->second_04 = lbl_8034B3C0;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
}

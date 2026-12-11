typedef unsigned int u32;

typedef struct CommandRowSetupTwoLayerStatePair {
    float first_00;
    float second_04;
} CommandRowSetupTwoLayerStatePair;

typedef struct CommandRowSetupTwoLayerStateState {
    float field_00;
    float field_04;
    u32 field_08;
    u32 field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32* field_20;
    CommandRowSetupTwoLayerStatePair* field_24;
    char pad_28[4];
    u32* field_2C;
    CommandRowSetupTwoLayerStatePair* field_30;
    char pad_34[0x10];
    u32 field_44;
} CommandRowSetupTwoLayerStateState;

extern const float lbl_8034B2C4;
extern const float lbl_8034B2D8;
extern const float lbl_8034B2DC;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;

extern u32 sprite_file_find_group(void* owner, int size);
extern void menu_draw_state_allocate_layers(CommandRowSetupTwoLayerStateState* state, int first, int second,
                        int third);

void command_row_setup_two_layer_state(CommandRowSetupTwoLayerStateState* state) {
    state->field_00 = lbl_8034B2D8;
    state->field_04 = lbl_8034B2DC;
    state->field_10 = lbl_8034B2C4;
    state->field_14 = lbl_8034B2DC;
    state->field_18 = lbl_8034B2C4;
    state->field_1C = lbl_8034B2DC;
    state->field_08 = 0;
    state->field_0C = 0;

    menu_draw_state_allocate_layers(state, 1, 0, 1);
    *state->field_20 = sprite_file_find_group(field_menu_sprites2, 0x0A);
    state->field_24->first_00 = lbl_8034B2DC;
    state->field_24->second_04 = lbl_8034B2DC;
    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 2);
    state->field_30->first_00 = lbl_8034B2DC;
    state->field_30->second_04 = lbl_8034B2DC;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
}

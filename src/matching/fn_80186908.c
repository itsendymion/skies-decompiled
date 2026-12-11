typedef unsigned int u32;

typedef struct ItemPanelSetupOneGroupStatePair {
    float first_00;
    float second_04;
} ItemPanelSetupOneGroupStatePair;

typedef struct ItemPanelSetupOneGroupStateState {
    float field_00;
    float field_04;
    u32 field_08;
    u32 field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    char pad_20[0x18];
    u32* field_38;
    ItemPanelSetupOneGroupStatePair* field_3C;
    char pad_40[4];
    u32 field_44;
} ItemPanelSetupOneGroupStateState;

extern const float lbl_8034B288;
extern const float lbl_8034B298;
extern const float lbl_8034B29C;
extern const float lbl_8034B2A0;
extern const float lbl_8034B2A4;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void* owner, int size);
extern void menu_draw_state_allocate_layers(ItemPanelSetupOneGroupStateState* state, int first, int second,
                        int third);

void item_panel_setup_one_group_state(ItemPanelSetupOneGroupStateState* state) {
    u32 value;

    state->field_00 = lbl_8034B298;
    state->field_04 = lbl_8034B288;
    state->field_10 = lbl_8034B29C;
    state->field_14 = lbl_8034B29C;
    state->field_18 = lbl_8034B29C;
    state->field_1C = lbl_8034B288;
    state->field_08 = 1;
    state->field_0C = 0;

    value = sprite_file_find_group(field_menu_sprites3, 0x4C);
    menu_draw_state_allocate_layers(state, 0, 1, 0);
    *state->field_38 = value;
    state->field_3C->first_00 = lbl_8034B2A0;
    state->field_3C->second_04 = lbl_8034B2A4;
    state->field_44 = 0;
}

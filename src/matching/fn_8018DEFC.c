typedef unsigned int u32;

typedef struct ShipStatusSetupOneGroupStatePair {
    float first_00;
    float second_04;
} ShipStatusSetupOneGroupStatePair;

typedef struct ShipStatusSetupOneGroupStateState {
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
    ShipStatusSetupOneGroupStatePair* field_3C;
    char pad_40[4];
    u32 field_44;
} ShipStatusSetupOneGroupStateState;

extern const float lbl_8034B400;
extern const float lbl_8034B404;
extern const float lbl_8034B408;
extern const float lbl_8034B40C;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void* owner, int size);
extern void menu_draw_state_allocate_layers(ShipStatusSetupOneGroupStateState* state, int first, int second,
                        int third);

void ship_status_setup_one_group_state(ShipStatusSetupOneGroupStateState* state) {
    u32 value;

    state->field_00 = lbl_8034B400;
    state->field_04 = lbl_8034B404;
    state->field_10 = lbl_8034B408;
    state->field_14 = lbl_8034B408;
    state->field_18 = lbl_8034B408;
    state->field_1C = lbl_8034B404;
    state->field_08 = 1;
    state->field_0C = 0;

    value = sprite_file_find_group(field_menu_sprites3, 0x4A);
    menu_draw_state_allocate_layers(state, 0, 1, 0);
    *state->field_38 = value;
    state->field_3C->first_00 = lbl_8034B40C;
    state->field_3C->second_04 = lbl_8034B404;
    state->field_44 = 0;
}

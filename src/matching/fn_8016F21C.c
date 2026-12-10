typedef signed char s8;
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
    char pad_40[4];
    u32 field_44;
} State;

extern const float lbl_8034AD58;
extern const float lbl_8034AD5C;
extern const float lbl_8034AD60;
extern const float lbl_8034AD64;
extern const float lbl_8034AD68;
extern const float lbl_8034AD6C;
extern const float lbl_8034AD70;
extern const float lbl_8034AD74;
extern const float lbl_8034AD78;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);

void party_panel_setup_state_by_variant(State* state, s8 variant, float value)
{
    u32 second_payload;

    state->field_00 = lbl_8034AD5C * (float)variant + lbl_8034AD58;
    state->field_04 = lbl_8034AD60;
    state->field_10 = lbl_8034AD64;
    state->field_14 = value;
    state->field_18 = lbl_8034AD68;
    state->field_1C = lbl_8034AD60;
    state->field_08 = 0;
    state->field_0C = 0;
    menu_draw_state_allocate_layers(state, 2, 1, 1);

    if (variant == 10 || variant == 11) {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 9);
    } else if (variant == 12 || variant == 13) {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x65);
    } else if (variant == 14 || variant == 15) {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x65);
    } else if (variant == 16 || variant == 17) {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 0x65);
    } else if (variant == 18 || variant == 19) {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 9);
    } else {
        state->field_20[0] = sprite_file_find_group(field_menu_sprites2, 6);
    }
    state->field_24[0].first_00 = lbl_8034AD60;
    state->field_24[0].second_04 = lbl_8034AD60;

    switch (variant) {
    case 0: second_payload = sprite_file_find_group(field_menu_sprites2, 0x15); break;
    case 1: second_payload = sprite_file_find_group(field_menu_sprites2, 0x18); break;
    case 2: second_payload = sprite_file_find_group(field_menu_sprites2, 0x17); break;
    case 3: second_payload = sprite_file_find_group(field_menu_sprites2, 0x14); break;
    case 4: second_payload = sprite_file_find_group(field_menu_sprites2, 0x14); break;
    case 5: second_payload = sprite_file_find_group(field_menu_sprites2, 0x1D); break;
    case 10: second_payload = sprite_file_find_group(field_menu_sprites2, 0x11); break;
    case 11: second_payload = sprite_file_find_group(field_menu_sprites2, 0x12); break;
    case 6: second_payload = sprite_file_find_group(field_menu_sprites2, 0x16); break;
    case 7: second_payload = sprite_file_find_group(field_menu_sprites2, 0x1A); break;
    case 8: second_payload = sprite_file_find_group(field_menu_sprites2, 0x19); break;
    case 9: second_payload = sprite_file_find_group(field_menu_sprites2, 0x13); break;
    case 12: second_payload = sprite_file_find_group(field_menu_sprites2, 0x1B); break;
    case 13: second_payload = sprite_file_find_group(field_menu_sprites2, 0x1C); break;
    case 14: second_payload = sprite_file_find_group(field_menu_sprites2, 0x6E); break;
    case 15: second_payload = sprite_file_find_group(field_menu_sprites2, 0x6F); break;
    case 16: second_payload = sprite_file_find_group(field_menu_sprites2, 0x66); break;
    case 17: second_payload = sprite_file_find_group(field_menu_sprites2, 0x67); break;
    case 18:
    case 19:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x48);
        break;
    default:
        second_payload = sprite_file_find_group(field_menu_sprites2, 0x15);
        break;
    }

    state->field_20[1] = second_payload;
    state->field_24[1].first_00 = lbl_8034AD6C;
    state->field_24[1].second_04 = lbl_8034AD70;
    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 1);
    state->field_30->first_00 = lbl_8034AD60;
    state->field_30->second_04 = lbl_8034AD60;
    *state->field_38 = sprite_file_find_group(field_menu_sprites3, 1);
    state->field_3C->first_00 = lbl_8034AD74;
    state->field_3C->second_04 = lbl_8034AD78;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 1);
}

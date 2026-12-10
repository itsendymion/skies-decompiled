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
    char pad_34[0x10];
    u32 field_44;
} State;

typedef struct Kind {
    s8 value;
} Kind;

extern const float lbl_8034B31C;
extern const float lbl_8034B320;
extern const float lbl_8034B334;
extern const float lbl_8034B338;
extern void* field_menu_sprites2;

extern u32 sprite_file_find_group(void*, int);
extern void menu_draw_state_allocate_layers(State*, int, int, int);

void command_list_setup_two_entry_state_by_kind(Kind* kind, State* state, s8 slot, float value)
{
    u32 first_payload;
    u32 second_payload;

    state->field_00 = lbl_8034B334;
    state->field_04 = lbl_8034B31C;
    state->field_10 = lbl_8034B320;
    state->field_14 = value;
    state->field_18 = lbl_8034B320;
    state->field_1C = lbl_8034B31C;
    state->field_08 = 0;
    state->field_0C = 0;

    switch (kind->value) {
    case 1:
        switch (slot) {
        case 0:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x21);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x34);
            break;
        case 1:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x22);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x35);
            break;
        case 2:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x23);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x37);
            break;
        case 3:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x24);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x36);
            break;
        case 4:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x25);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x38);
            break;
        case 5:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x26);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x39);
            break;
        default:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x21);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x34);
            break;
        }
        break;
    case 0:
        switch (slot) {
        case 0:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x21);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x32);
            break;
        case 1:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x22);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x5D);
            break;
        case 2:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x23);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x31);
            break;
        case 3:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x24);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x33);
            break;
        case 4:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x25);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x41);
            break;
        case 5:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x26);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x3C);
            break;
        default:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x21);
            second_payload = sprite_file_find_group(field_menu_sprites2, 0x32);
            break;
        }
        break;
    }

    menu_draw_state_allocate_layers(state, 2, 0, 0);
    state->field_20[0] = first_payload;
    state->field_24[0].first_00 = lbl_8034B31C;
    state->field_24[0].second_04 = lbl_8034B338;
    state->field_20[1] = second_payload;
    state->field_24[1].first_00 = (float)(slot * 0x30 + 0x14);
    state->field_24[1].second_04 = lbl_8034B338;
    state->field_44 = 0;
}

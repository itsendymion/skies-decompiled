typedef signed char s8;
typedef unsigned char u8;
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

typedef struct Config {
    s8 field_00;
    s8 field_01;
    s8 field_02;
    s8 field_03;
} Config;

typedef struct Owner {
    char pad_00[0x74];
    State state_74;
    Config* config_BC;
} Owner;

extern const float lbl_8034B3C0;
extern const float lbl_8034B3C8;
extern const float lbl_8034B3CC;
extern const float lbl_8034B3E8;
extern void* field_menu_sprites0;
extern void* field_menu_sprites2;
extern void* field_menu_sprites3;

extern u32 sprite_file_find_group(void*, int);
extern void field_menu_tint_icon_by_member(u8, u32);
extern void menu_draw_state_allocate_layers(State*, int, int, int);
extern void menu_draw_state_set_layer_entry(State*, int, u32, int, int, int);

void status_panel_setup_state_by_group(Owner *owner, s8 group, s8 slot, float value)
{
    State* state = &owner->state_74;
    Config* config = owner->config_BC;

    state->field_00 = lbl_8034B3CC * config->field_01 + lbl_8034B3C8;
    state->field_04 = lbl_8034B3C0;
    state->field_10 = lbl_8034B3E8;
    state->field_14 = value;
    state->field_18 = lbl_8034B3E8;
    state->field_1C = lbl_8034B3C0;
    state->field_08 = 0;
    state->field_0C = 0;

    switch (group) {
    case 0:
        switch (slot) {
        case 0:
            menu_draw_state_allocate_layers(state, 1, 8, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x1B), 0x1C, 6, 2);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x28), 0x34, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x1C), 0xA0, 6, 2);
            menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x29), 0xB8, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x19), 0x1C, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 5, sprite_file_find_group(field_menu_sprites3, 0x26), 0x34, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 6, sprite_file_find_group(field_menu_sprites3, 0x55), 0xA0, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 7, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
            break;
        case 1:
            menu_draw_state_allocate_layers(state, 1, 7, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x17), 0x1C, 6, 2);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x24), 0x34, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x18), 0xA0, 6, 2);
            menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x25), 0xB8, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x12), 0x1C, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 5, sprite_file_find_group(field_menu_sprites3, 0x1F), 0x34, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 6, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
            break;
        case 2:
            menu_draw_state_allocate_layers(state, 1, 5, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x1A), 0x1C, 6, 2);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x27), 0x34, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x16), 0x1C, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x23), 0x34, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
            break;
        case 3:
            menu_draw_state_allocate_layers(state, 1, 1, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x36), 0x0C, 0x1F, 2);
            break;
        }
        break;
    case 1:
        switch (slot) {
        case 0: {
            u32 payload;

            menu_draw_state_allocate_layers(state, 3, 1, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            switch (config->field_03) {
            case 0: payload = sprite_file_find_group(field_menu_sprites2, 0x2B); break;
            case 1: payload = sprite_file_find_group(field_menu_sprites2, 0x2C); break;
            case 2: payload = sprite_file_find_group(field_menu_sprites2, 0x2D); break;
            case 3: payload = sprite_file_find_group(field_menu_sprites2, 0x2E); break;
            case 4: payload = sprite_file_find_group(field_menu_sprites2, 0x2F); break;
            case 5: payload = sprite_file_find_group(field_menu_sprites2, 0x30); break;
            }
            field_menu_tint_icon_by_member(config->field_03, payload);
            menu_draw_state_set_layer_entry(state, 1, payload, 0x1C, 6, 0);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites2, 0x31), 0x1C, 0x1E, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x38), 0x12, 6, 2);
            break;
        }
        case 1:
            menu_draw_state_allocate_layers(state, 2, 1, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites2, 0x33), 0x1C, 6, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x38), 0x12, 6, 2);
            break;
        case 2:
            menu_draw_state_allocate_layers(state, 1, 9, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x10), 0x1C, 6, 2);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x1D), 0x34, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x11), 0xA0, 6, 2);
            menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x1E), 0xB8, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x12), 0x1C, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 5, sprite_file_find_group(field_menu_sprites3, 0x1F), 0x34, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 6, sprite_file_find_group(field_menu_sprites3, 0x13), 0xA0, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 7, sprite_file_find_group(field_menu_sprites3, 0x20), 0xB8, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 8, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
            break;
        case 3:
            menu_draw_state_allocate_layers(state, 1, 7, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x14), 0x1C, 6, 2);
            menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x21), 0x34, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x15), 0xA0, 6, 2);
            menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x22), 0xB8, 0x0A, 2);
            menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x16), 0x1C, 0x1E, 2);
            menu_draw_state_set_layer_entry(state, 5, sprite_file_find_group(field_menu_sprites3, 0x23), 0x34, 0x22, 2);
            menu_draw_state_set_layer_entry(state, 6, sprite_file_find_group(field_menu_sprites3, 4), 8, 6, 2);
            break;
        case 4:
            menu_draw_state_allocate_layers(state, 1, 1, 1);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
            menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x36), 0x0C, 0x1F, 2);
            break;
        }
        break;
    case 2: {
        u32 first_payload;
        u32 second_payload;

        switch (slot) {
        case 0:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x34);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x2B);
            break;
        case 1:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x35);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x2C);
            break;
        case 2:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x37);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x2E);
            break;
        case 3:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x36);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x2D);
            break;
        case 4:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x38);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x2F);
            break;
        case 5:
            first_payload = sprite_file_find_group(field_menu_sprites2, 0x39);
            second_payload = sprite_file_find_group(field_menu_sprites3, 0x30);
            break;
        }
        menu_draw_state_allocate_layers(state, 2, 5, 1);
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
        menu_draw_state_set_layer_entry(state, 1, first_payload, 0x0C, 6, 0);
        menu_draw_state_set_layer_entry(state, 0, second_payload, 0x24, 0x0A, 2);
        menu_draw_state_set_layer_entry(state, 1, sprite_file_find_group(field_menu_sprites3, 0x31), 0x38, 0x0A, 2);
        menu_draw_state_set_layer_entry(state, 2, sprite_file_find_group(field_menu_sprites3, 0x32), 0x71, 0x0A, 2);
        menu_draw_state_set_layer_entry(state, 3, sprite_file_find_group(field_menu_sprites3, 0x33), 0x71, 0x22, 2);
        menu_draw_state_set_layer_entry(state, 4, sprite_file_find_group(field_menu_sprites3, 0x2A), 7, 6, 2);
        break;
    }
    default:
        menu_draw_state_allocate_layers(state, 1, 1, 1);
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites2, 0x0A), 0, 0, 0);
        menu_draw_state_set_layer_entry(state, 0, sprite_file_find_group(field_menu_sprites3, 0x10), 0x1C, 6, 2);
        break;
    }

    *state->field_2C = sprite_file_find_group(field_menu_sprites0, 2);
    state->field_30->first_00 = lbl_8034B3C0;
    state->field_30->second_04 = lbl_8034B3C0;
    config->field_02 = group;
    state->field_44 = sprite_file_find_group(field_menu_sprites2, 4);
}

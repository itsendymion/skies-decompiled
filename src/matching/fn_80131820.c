typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ResourceChild {
    unsigned char pad_00[0x14];
    u32 color_14;
} ResourceChild;

typedef struct Resource {
    unsigned char pad_00[4];
    ResourceChild *child_04;
    s32 count_08;
    unsigned char pad_0C[8];
    f32 x_14;
    f32 y_18;
} Resource;

typedef struct Payload {
    unsigned char pad_00[2];
    s8 hide_markers_02;
    s8 row_03;
    f32 phase_04;
    s8 direction_08;
    s8 cells_09[8][4][4];
    s8 markers_89[8][4];
    s8 choices[4];
    s8 selected;
    s8 table_select_AE;
} Payload;

typedef struct State {
    unsigned char pad_00[0x24];
    Payload *payload_24;
    Resource **resources_28;
} State;

typedef struct DrawArg {
    Resource *resource_00;
    f32 x_04;
    f32 y_08;
    u32 flags_0C;
    u32 mode_10;
    f32 scale_x_14;
    f32 scale_y_18;
} DrawArg;

extern State *ship_choice_grid;
extern void *ship_hud_sprites2;
extern const float lbl_8034A580;
extern const float lbl_8034A584;
extern const float lbl_8034A588;
extern const float lbl_8034A58C;
extern const float lbl_8034A590;
extern const float lbl_8034A594;
extern Resource *sprite_file_find_group(void *bank, int id);
extern void ship_draw_sprite_group_context_f0(DrawArg *arg);

void ship_grid_panel_draw_choice_icons(void)
{
    DrawArg arg;
    f32 base_x;
    f32 base;
    s8 i;

    {
        State *state = ship_choice_grid;
        Resource **resources = state->resources_28;

        base_x = lbl_8034A584;
        base_x = base_x * (resources[0]->count_08 + resources[1]->count_08) + lbl_8034A580;
    }
    base = lbl_8034A588 + base_x;
    for (i = 0; i < 4; ++i) {
        s8 kind = ship_choice_grid->payload_24->choices[i];
        Resource *resource;
        float scale;

        if (kind == -1) {
            continue;
        }
        switch (kind) {
        case 0:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x72);
            break;
        case 1:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x73);
            break;
        case 2:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x74);
            break;
        case 3:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x75);
            break;
        case 4:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x76);
            break;
        case 5:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x77);
            break;
        default:
            resource = sprite_file_find_group(ship_hud_sprites2, 0x72);
            break;
        }
        resource->x_14 = lbl_8034A58C;
        resource->y_18 = (float)(i * 25 + 109);
        scale = i == ship_choice_grid->payload_24->selected ? lbl_8034A590 : lbl_8034A594;
        arg.resource_00 = resource;
        arg.x_04 = base;
        arg.y_08 = lbl_8034A590;
        arg.flags_0C = 0;
        arg.mode_10 = 0;
        arg.scale_x_14 = scale;
        arg.scale_y_18 = lbl_8034A590;
        ship_draw_sprite_group_context_f0(&arg);
    }
}

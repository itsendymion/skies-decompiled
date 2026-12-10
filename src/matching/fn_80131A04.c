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
    unsigned char pad_A9[5];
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
extern void *ship_hud_sprites3;
extern u32 sprite_group_draw_unblended;

extern const f32 lbl_8034A580;
extern const f32 lbl_8034A584;
extern const f32 lbl_8034A590;
extern const f32 lbl_8034A5A0;
extern const f32 lbl_8034A5A4;
extern const f32 lbl_8034A5A8;
extern const f32 lbl_8034A5AC;
extern const f32 lbl_8034A5B0;
extern const f32 lbl_8034A5B4;
extern const f32 lbl_8034A5BC;

extern Resource *sprite_file_find_group(void *table, s32 index);
extern void ship_draw_sprite_group_context_f0(DrawArg *arg);

void ship_grid_panel_draw_cells(void)
{
    DrawArg arg;
    f32 base_x;
    f32 marker_x;
    s8 row;
    s8 column;
    s8 layer;

    {
        State *state = ship_choice_grid;
        Payload *payload = state->payload_24;
        Resource **resources = state->resources_28;

        base_x = lbl_8034A584 *
                     (resources[0]->count_08 + resources[1]->count_08) +
                 lbl_8034A580;
        payload->phase_04 +=
            (lbl_8034A5A0 * payload->direction_08) / lbl_8034A5A4;
    }

    if (ship_choice_grid->payload_24->phase_04 < lbl_8034A5A8 ||
        lbl_8034A5AC < ship_choice_grid->payload_24->phase_04) {
        ship_choice_grid->payload_24->direction_08 *= -1;
        ship_choice_grid->payload_24->phase_04 +=
            (lbl_8034A5A0 * ship_choice_grid->payload_24->direction_08) /
            lbl_8034A5A4;
    }

    marker_x = lbl_8034A5B0 + base_x;

    for (row = 0; row < 8; row++) {
        for (column = 0; column < 4; column++) {
            s8 marker = ship_choice_grid->payload_24->markers_89[row][column];

            for (layer = 0; layer < 4; layer++) {
                s8 cell = ship_choice_grid->payload_24->cells_09[row][column][layer];
                Resource *resource;

                if (cell == -1) {
                    continue;
                }

                switch (cell) {
                case 0: resource = sprite_file_find_group(ship_hud_sprites2, 0x54); break;
                case 1: resource = sprite_file_find_group(ship_hud_sprites2, 0x55); break;
                case 2: resource = sprite_file_find_group(ship_hud_sprites2, 0x56); break;
                case 3: resource = sprite_file_find_group(ship_hud_sprites2, 0x57); break;
                case 4: resource = sprite_file_find_group(ship_hud_sprites2, 0x58); break;
                case 5: resource = sprite_file_find_group(ship_hud_sprites2, 0x59); break;
                case 6: resource = sprite_file_find_group(ship_hud_sprites2, 0x5B); break;
                case 7: resource = sprite_file_find_group(ship_hud_sprites2, 0x5A); break;
                case 8: resource = sprite_file_find_group(ship_hud_sprites2, 0x5C); break;
                case 9: resource = sprite_file_find_group(ship_hud_sprites2, 0x5D); break;
                case 10: resource = sprite_file_find_group(ship_hud_sprites2, 0x5E); break;
                case 11: resource = sprite_file_find_group(ship_hud_sprites2, 0x5F); break;
                case 12: resource = sprite_file_find_group(ship_hud_sprites2, 0x60); break;
                case 13: resource = sprite_file_find_group(ship_hud_sprites2, 0x61); break;
                case 14: resource = sprite_file_find_group(ship_hud_sprites2, 0x62); break;
                case 15: resource = sprite_file_find_group(ship_hud_sprites2, 0x71); break;
                case 16: resource = sprite_file_find_group(ship_hud_sprites2, 0x63); break;
                case 17: resource = sprite_file_find_group(ship_hud_sprites2, 0x78); break;
                case 18: resource = sprite_file_find_group(ship_hud_sprites2, 0x79); break;
                case 19: resource = sprite_file_find_group(ship_hud_sprites2, 0x7F); break;
                case 20: resource = sprite_file_find_group(ship_hud_sprites2, 0x80); break;
                case 21: resource = sprite_file_find_group(ship_hud_sprites2, 0x81); break;
                case 22: resource = sprite_file_find_group(ship_hud_sprites2, 0x89); break;
                case 23: resource = sprite_file_find_group(ship_hud_sprites2, 0x8A); break;
                case 24: resource = sprite_file_find_group(ship_hud_sprites2, 0x8B); break;
                case 25: resource = sprite_file_find_group(ship_hud_sprites2, 0x88); break;
                default: resource = sprite_file_find_group(ship_hud_sprites2, 0x54); break;
                }

                resource->x_14 = (f32)(row * 25 + 250);
                resource->y_18 = (f32)(column * 25 + 109);
                arg.resource_00 = resource;
                arg.x_04 = lbl_8034A584 * (f32)layer + base_x;
                arg.y_08 = lbl_8034A590;
                arg.flags_0C = 0;
                arg.mode_10 = 0;
                arg.scale_x_14 = lbl_8034A590;
                arg.scale_y_18 = lbl_8034A590;

                if (resource == sprite_file_find_group(ship_hud_sprites2, 0x63)) {
                    sprite_group_draw_unblended = 1;
                }
                ship_draw_sprite_group_context_f0(&arg);
                sprite_group_draw_unblended = 0;
            }

            if (marker != -1) {
                Resource *resource = sprite_file_find_group(ship_hud_sprites2, 0x6C);
                u32 color;
                f32 phase;

                switch (marker) {
                case 1:
                    color = 0x28808040;
                    phase = lbl_8034A590;
                    break;
                case 2:
                    color = 0xB4404080;
                    phase = lbl_8034A590;
                    break;
                case 0:
                    color = 0xB4808040;
                    phase = ship_choice_grid->payload_24->phase_04;
                    break;
                default:
                    color = 2;
                    phase = lbl_8034A590;
                    break;
                }

                resource->x_14 = (f32)(row * 25 + 250);
                resource->y_18 = (f32)(column * 25 + 109);
                resource->child_04->color_14 = color;
                arg.resource_00 = resource;
                arg.x_04 = marker_x;
                arg.y_08 = lbl_8034A590;
                arg.flags_0C = 0;
                arg.mode_10 = 1;
                arg.scale_x_14 = lbl_8034A590;
                arg.scale_y_18 = phase;
                ship_draw_sprite_group_context_f0(&arg);
            }
        }
    }

    if (ship_choice_grid->payload_24->hide_markers_02 == 0) {
        Resource *resource;

        if (ship_choice_grid->payload_24->table_select_AE == 3) {
            resource = sprite_file_find_group(ship_hud_sprites2, 0x6F);
        } else {
            resource = sprite_file_find_group(ship_hud_sprites3, 0x6F);
        }
        {
            f32 one = 1.0f;
            f32 depth = -1.1f;

            resource->x_14 = lbl_8034A5B4;
            resource->y_18 =
                (f32)(ship_choice_grid->payload_24->row_03 * 25 + 114);
            arg.resource_00 = resource;
            arg.x_04 = depth;
            arg.y_08 = one;
            arg.flags_0C = 0;
            arg.mode_10 = 0;
            arg.scale_x_14 = one;
            arg.scale_y_18 = one;
            ship_draw_sprite_group_context_f0(&arg);
        }

        {
            f32 phase = ship_choice_grid->payload_24->phase_04;

            if (ship_choice_grid->payload_24->table_select_AE == 3) {
                resource = sprite_file_find_group(ship_hud_sprites2, 0x70);
            } else {
                resource = sprite_file_find_group(ship_hud_sprites3, 0x70);
            }

            {
                f32 one = 1.0f;
                f32 depth = -1.0998f;

                resource->x_14 = lbl_8034A5BC;
                resource->y_18 =
                    (f32)(ship_choice_grid->payload_24->row_03 * 25 + 109);
                arg.resource_00 = resource;
                arg.x_04 = depth;
                arg.y_08 = one;
                arg.flags_0C = 0;
                arg.mode_10 = 1;
                arg.scale_x_14 = one;
                arg.scale_y_18 = phase;
                ship_draw_sprite_group_context_f0(&arg);
            }
        }
    }
}

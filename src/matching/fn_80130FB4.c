typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef union ShipRankPanelDrawRowMarkersStateByte {
    u8 raw;
    s8 signed_value;
} ShipRankPanelDrawRowMarkersStateByte;

typedef struct ShipRankPanelDrawRowMarkersChild {
    u8 pad_00[0x14];
    u32 color_14;
} ShipRankPanelDrawRowMarkersChild;

typedef struct ShipRankPanelDrawRowMarkersResource {
    u8 pad_00[4];
    ShipRankPanelDrawRowMarkersChild *child_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} ShipRankPanelDrawRowMarkersResource;

typedef struct ShipRankPanelDrawRowMarkersPayload {
    u8 pad_00;
    ShipRankPanelDrawRowMarkersStateByte state_01;
    u8 pad_02[6];
    s8 mask_08;
    u8 pad_09[0x23];
    u32 colors_2C[8];
    f32 scale_x_4C[8];
    f32 scale_y_6C[8];
    f32 x_8C;
    f32 y_90;
    s8 count_94;
    u8 pad_95[0x13];
    s32 kinds_A8[8];
} ShipRankPanelDrawRowMarkersPayload;

typedef struct ShipRankPanelDrawRowMarkersState {
    u8 pad_00[0x24];
    ShipRankPanelDrawRowMarkersPayload *payload_24;
    ShipRankPanelDrawRowMarkersResource **resources_28;
} ShipRankPanelDrawRowMarkersState;

typedef struct ShipRankPanelDrawRowMarkersDrawArg {
    ShipRankPanelDrawRowMarkersResource *resource_00;
    f32 x_04;
    f32 y_08;
    u32 flags_0C;
    u32 mode_10;
    f32 scale_x_14;
    f32 scale_y_18;
} ShipRankPanelDrawRowMarkersDrawArg;

extern ShipRankPanelDrawRowMarkersState *ship_rank_panel;
extern void *ship_hud_sprites2;
extern const f32 lbl_8034A564;
extern const f32 lbl_8034A578;
extern const f32 lbl_8034A57C;

extern ShipRankPanelDrawRowMarkersResource *sprite_file_find_group(void *table, s32 index);
extern void ship_draw_sprite_group_context_f0(ShipRankPanelDrawRowMarkersDrawArg *arg);

void ship_rank_panel_draw_row_markers(void)
{
    ShipRankPanelDrawRowMarkersDrawArg arg;
    s32 i;
    s32 base_y;
    s32 x;
    ShipRankPanelDrawRowMarkersPayload *payload;
    f32 scale_y;
    f32 scale_x;

    base_y = (s16)(s32)ship_rank_panel->payload_24->x_8C;
    x = (s32)ship_rank_panel->payload_24->y_90;
    for (i = 0; i < ship_rank_panel->payload_24->count_94 * 2; i++) {
        if (i >= ship_rank_panel->payload_24->count_94) {
            u8 raw_state = ship_rank_panel->payload_24->state_01.raw;
            s8 state = ship_rank_panel->payload_24->state_01.signed_value;
            s32 disabled;

            if (state == 13 || (u8)(raw_state - 14) <= 1 || state == 16) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (disabled == 1) {
                continue;
            }
        }
        if ((ship_rank_panel->payload_24->mask_08 & (1 << i)) == 0) {
            continue;
        }
        arg.resource_00 = ship_rank_panel->resources_28[2];
        arg.resource_00->x_14 = (f32)(base_y + i * 25);
        arg.resource_00->y_18 = (f32)(s16)x;
        payload = ship_rank_panel->payload_24;
        scale_x = payload->scale_x_4C[i];
        scale_y = payload->scale_y_6C[i];
        arg.resource_00->child_04->color_14 = payload->colors_2C[i];
        arg.x_04 = lbl_8034A578;
        arg.y_08 = lbl_8034A564;
        arg.flags_0C = 0;
        arg.mode_10 = 0;
        arg.scale_x_14 = scale_x;
        arg.scale_y_18 = scale_y;
        ship_draw_sprite_group_context_f0(&arg);

        if (ship_rank_panel->payload_24->kinds_A8[i] == 0) {
            continue;
        }
        switch (ship_rank_panel->payload_24->kinds_A8[i]) {
        case 1:
            arg.resource_00 = sprite_file_find_group(ship_hud_sprites2, 0x7C);
            break;
        case 2:
            arg.resource_00 = sprite_file_find_group(ship_hud_sprites2, 0x7D);
            break;
        case 3:
            arg.resource_00 = sprite_file_find_group(ship_hud_sprites2, 0x7E);
            break;
        default:
            arg.resource_00 = sprite_file_find_group(ship_hud_sprites2, 0x7C);
            break;
        }
        arg.resource_00->x_14 = (f32)(base_y + i * 25);
        arg.resource_00->y_18 = (f32)(s16)x;
        payload = ship_rank_panel->payload_24;
        scale_x = payload->scale_x_4C[i];
        scale_y = payload->scale_y_6C[i];
        arg.x_04 = lbl_8034A57C;
        arg.y_08 = lbl_8034A564;
        arg.flags_0C = 0;
        arg.mode_10 = 0;
        arg.scale_x_14 = scale_x;
        arg.scale_y_18 = scale_y;
        ship_draw_sprite_group_context_f0(&arg);
    }
}

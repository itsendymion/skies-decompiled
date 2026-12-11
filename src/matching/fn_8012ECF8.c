typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipBattleListDrawCommandsResource {
    void *field_00;
    u8 pad_04[0x10];
    u32 color_14;
    f32 field_18;
} ShipBattleListDrawCommandsResource;

typedef struct ShipBattleListDrawCommandsSprite {
    u8 pad_00[4];
    ShipBattleListDrawCommandsResource *resource_04;
    u8 pad_08[0x10];
    f32 field_18;
} ShipBattleListDrawCommandsSprite;

typedef struct ShipBattleListDrawCommandsPayload {
    u8 pad_00[2];
    s8 kind_02;
    u8 pad_03;
    s16 mask_04;
    s8 selected_06;
    s8 flag_07;
    u8 pad_08;
    s8 index_09;
    u8 pad_0A[0x27];
    s8 flag_31;
    u8 pad_32[2];
    f32 alpha_34;
} ShipBattleListDrawCommandsPayload;

typedef struct ShipBattleListDrawCommandsState {
    u8 pad_00[0x24];
    ShipBattleListDrawCommandsPayload *payload_24;
    ShipBattleListDrawCommandsSprite **sprites_28;
} ShipBattleListDrawCommandsState;

typedef struct ShipBattleListDrawCommandsArg {
    ShipBattleListDrawCommandsSprite *list;
    f32 depth_04;
    f32 angle_08;
    u32 flags_0C;
    u32 mode_10;
    f32 rgb_14;
    f32 alpha_18;
} ShipBattleListDrawCommandsArg;

extern ShipBattleListDrawCommandsState *ship_battle_list;
extern void *ship_hud_sprites2;
extern const f32 lbl_8034A4D8;
extern const f32 lbl_8034A4DC;
extern const f32 lbl_8034A4E0;
extern const f32 lbl_8034A504;
extern const f32 lbl_8034A508;
extern const f32 lbl_8034A50C;
extern const f32 lbl_8034A510;
extern const f32 lbl_8034A514;

extern void ship_draw_sprite_group_context_f0(ShipBattleListDrawCommandsArg *arg);
extern ShipBattleListDrawCommandsSprite *sprite_file_find_group(void *table, s32 index);

void ship_battle_list_draw_commands(void)
{
    ShipBattleListDrawCommandsArg arg;
    ShipBattleListDrawCommandsPayload *payload;
    s32 i;
    u32 mode;
    f32 alpha;
    s32 set;

    for (i = 0; i < 16; i++) {
        if (i >= 0 && i < 9) {
        } else if (i >= 9 && i < 11) {
            arg.list = ship_battle_list->sprites_28[i];
            if (i == 9) {
                payload = ship_battle_list->payload_24;
                if (payload->kind_02 != 2) {
                    switch (payload->selected_06) {
                    case 0:
                        if (payload->kind_02 == 3) {
                            arg.list->resource_04->color_14 = 0xC8101010;
                        } else {
                            arg.list->resource_04->color_14 = 0xC8004000;
                        }
                        break;
                    case 1:
                        arg.list->resource_04->color_14 = 0xC8400000;
                        break;
                    case 2:
                        arg.list->resource_04->color_14 = 0xC820002A;
                        break;
                    case 3:
                        arg.list->resource_04->color_14 = 0xC8000040;
                        break;
                    case 4:
                        arg.list->resource_04->color_14 = 0xC82A2000;
                        break;
                    case 5:
                        arg.list->resource_04->color_14 = 0xDC101820;
                        break;
                    case 6:
                    case 7:
                        arg.list->resource_04->color_14 = 0xC8101010;
                        break;
                    case 8:
                    case 9:
                    default:
                        arg.list->resource_04->color_14 = 0xC8101010;
                        break;
                    }
                    arg.depth_04 = lbl_8034A4E0 * (f32)i + lbl_8034A504;
                    arg.angle_08 = lbl_8034A4D8;
                    arg.flags_0C = 0;
                    arg.mode_10 = 0;
                    arg.rgb_14 = lbl_8034A4D8;
                    arg.alpha_18 = lbl_8034A4D8;
                    ship_draw_sprite_group_context_f0(&arg);
                }
            } else {
                switch (ship_battle_list->payload_24->kind_02) {
                case 2:
                    arg.list = sprite_file_find_group(ship_hud_sprites2, 0x2B);
                    break;
                default:
                    arg.list = sprite_file_find_group(ship_hud_sprites2, 0x20);
                    break;
                }
                arg.depth_04 = lbl_8034A4E0 * (f32)i + lbl_8034A504;
                arg.angle_08 = lbl_8034A4D8;
                arg.flags_0C = 0;
                arg.mode_10 = 0;
                arg.rgb_14 = lbl_8034A4D8;
                arg.alpha_18 = lbl_8034A4D8;
                ship_draw_sprite_group_context_f0(&arg);
            }
        } else if (i >= 11 && i < 12) {
        } else if (i >= 12 && i < 15) {
            if (ship_battle_list->payload_24->flag_31 == 1 && ship_battle_list->payload_24->flag_07 != 1) {
                arg.list = ship_battle_list->sprites_28[i];
                arg.depth_04 = lbl_8034A50C * (lbl_8034A510 * (f32)i) + lbl_8034A508;
                if (i != 14) {
                    mode = 0;
                    alpha = lbl_8034A4D8;
                } else {
                    mode = 1;
                    alpha = ship_battle_list->payload_24->alpha_34;
                }
                arg.angle_08 = lbl_8034A4D8;
                arg.flags_0C = 0;
                arg.mode_10 = mode;
                arg.rgb_14 = lbl_8034A4D8;
                arg.alpha_18 = alpha;
                ship_draw_sprite_group_context_f0(&arg);
            }
        } else if (i >= 15) {
            payload = ship_battle_list->payload_24;
            if (payload->index_09 != -1) {
                arg.list = ship_battle_list->sprites_28[i];
                arg.list->field_18 = (f32)(payload->index_09 * 0x18 + 0x12A);
                arg.depth_04 = lbl_8034A514;
                arg.angle_08 = lbl_8034A4D8;
                arg.flags_0C = 0;
                arg.mode_10 = 1;
                arg.rgb_14 = lbl_8034A4D8;
                arg.alpha_18 = lbl_8034A4D8;
                ship_draw_sprite_group_context_f0(&arg);
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (i >= 0 && i < 9) {
            set = !!(ship_battle_list->payload_24->mask_04 & (1 << i));
            if (set == 1) {
                arg.list = ship_battle_list->sprites_28[i];
                if (i == ship_battle_list->payload_24->selected_06) {
                    arg.depth_04 = lbl_8034A4DC;
                } else {
                    arg.depth_04 = lbl_8034A504;
                }
                arg.angle_08 = lbl_8034A4D8;
                arg.flags_0C = 0;
                arg.mode_10 = 0;
                arg.rgb_14 = lbl_8034A4D8;
                arg.alpha_18 = lbl_8034A4D8;
                ship_draw_sprite_group_context_f0(&arg);
            }
        }
    }
}

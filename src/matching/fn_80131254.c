typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipRankPanelPayloadInitPayload {
    u8 pad_00;
    u8 mode_01;
    u8 pad_02[2];
    u32 field_04;
    s8 state_08;
    u8 pad_09[0x23];
    u32 color_2C;
    u32 color_30;
    u32 color_34;
    u32 color_38;
    u32 color_3C;
    u32 color_40;
    u32 color_44;
    u32 color_48;
    f32 value_4C;
    f32 value_50;
    f32 value_54;
    f32 value_58;
    f32 value_5C;
    f32 value_60;
    f32 value_64;
    f32 value_68;
    f32 value_6C;
    f32 value_70;
    f32 value_74;
    f32 value_78;
    f32 value_7C;
    f32 value_80;
    f32 value_84;
    f32 value_88;
    f32 value_8C;
    f32 value_90;
    s8 setting_94;
    f32 value_98;
    f32 value_9C;
    f32 value_A0;
    s16 selection_A4;
} ShipRankPanelPayloadInitPayload;

typedef struct ShipRankPanelPayloadInitState {
    u8 pad_00[0x24];
    ShipRankPanelPayloadInitPayload *payload_24;
    void **resources_28;
} ShipRankPanelPayloadInitState;

extern u8 party_derived_stats[];
extern void *ship_hud_sprites2;
extern void *ship_hud_sprites3;
extern ShipRankPanelPayloadInitState *ship_rank_panel;
extern void *sprite_file_find_group(void *, s32);
extern const f32 lbl_8034A558;
extern const f32 lbl_8034A55C;
extern const f32 lbl_8034A560;
extern const f32 lbl_8034A564;

void ship_rank_panel_payload_init(void *unused)
{
    (void)unused;
    if ((ship_rank_panel->payload_24->setting_94 = party_derived_stats[0x2D4]) == 3) {
        ship_rank_panel->resources_28[0] = sprite_file_find_group(ship_hud_sprites2, 0x64);
        ship_rank_panel->resources_28[4] = sprite_file_find_group(ship_hud_sprites2, 0x68);
        ship_rank_panel->resources_28[6] = sprite_file_find_group(ship_hud_sprites2, 0x84);
        ship_rank_panel->resources_28[1] = sprite_file_find_group(ship_hud_sprites2, 0x83);
    } else {
        ship_rank_panel->resources_28[0] = sprite_file_find_group(ship_hud_sprites3, 0x64);
        ship_rank_panel->resources_28[4] = sprite_file_find_group(ship_hud_sprites3, 0x68);
        ship_rank_panel->resources_28[6] = sprite_file_find_group(ship_hud_sprites3, 0x84);
        ship_rank_panel->resources_28[1] = sprite_file_find_group(ship_hud_sprites3, 0x83);
    }
    ship_rank_panel->payload_24->color_2C = 0xFF40DC40;
    ship_rank_panel->payload_24->value_4C = lbl_8034A564;
    ship_rank_panel->payload_24->value_6C = lbl_8034A564;
    ship_rank_panel->payload_24->color_30 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_50 = lbl_8034A564;
    ship_rank_panel->payload_24->value_70 = lbl_8034A564;
    ship_rank_panel->payload_24->color_34 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_54 = lbl_8034A564;
    ship_rank_panel->payload_24->value_74 = lbl_8034A564;
    ship_rank_panel->payload_24->color_38 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_58 = lbl_8034A564;
    ship_rank_panel->payload_24->value_78 = lbl_8034A564;
    ship_rank_panel->payload_24->color_3C = 0xFF40DC40;
    ship_rank_panel->payload_24->value_5C = lbl_8034A564;
    ship_rank_panel->payload_24->value_7C = lbl_8034A564;
    ship_rank_panel->payload_24->color_40 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_60 = lbl_8034A564;
    ship_rank_panel->payload_24->value_80 = lbl_8034A564;
    ship_rank_panel->payload_24->color_44 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_64 = lbl_8034A564;
    ship_rank_panel->payload_24->value_84 = lbl_8034A564;
    ship_rank_panel->payload_24->color_48 = 0xFF40DC40;
    ship_rank_panel->payload_24->value_68 = lbl_8034A564;
    ship_rank_panel->payload_24->value_88 = lbl_8034A564;
    ship_rank_panel->payload_24->state_08 = -1;
    ship_rank_panel->payload_24->value_8C = lbl_8034A55C;
    ship_rank_panel->payload_24->value_90 = lbl_8034A560;
    ship_rank_panel->payload_24->selection_A4 = 0;
    ship_rank_panel->payload_24->mode_01 = 0;
    ship_rank_panel->payload_24->field_04 = 0;
    ship_rank_panel->payload_24->value_98 = lbl_8034A558;
    ship_rank_panel->payload_24->value_9C = lbl_8034A558;
    ship_rank_panel->payload_24->value_A0 = lbl_8034A558;
}

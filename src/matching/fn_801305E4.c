typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipRankPanelRunState {
    s8 done_00;
    s8 mode_01;
    u8 pad_02[2];
    s32 counter_04;
    s8 flags_08;
    u8 pad_09[0x43];
    f32 left_4C[8];
    f32 right_6C[8];
    f32 value_8C;
    f32 value_90;
    s8 count_94;
    u8 pad_95[3];
    f32 rate_98;
    f32 step_9C;
    f32 step_A0;
    u8 pad_A4[4];
    u32 current_A8[8];
    u32 target_C8[8];
} ShipRankPanelRunState;

typedef struct ShipRankPanelRunObject {
    u8 pad_00[0x18];
    void *resource_18;
} ShipRankPanelRunObject;

typedef struct ShipRankPanelRunGlobal {
    u8 pad_00[0x24];
    ShipRankPanelRunState *state_24;
    ShipRankPanelRunObject *object_28;
} ShipRankPanelRunGlobal;

extern ShipRankPanelRunGlobal *ship_rank_panel;
extern void *ship_rank_icons[][4];
extern const f32 lbl_8034A550;
extern const f32 lbl_8034A554;
extern const f32 lbl_8034A558;
extern const f32 lbl_8034A55C;
extern const f32 lbl_8034A560;
extern const f32 lbl_8034A564;

extern void ship_rank_panel_colours_all(void);
extern void ship_rank_panel_draw_entries(void);

static inline void copy_targets(void)
{
    ship_rank_panel->state_24->current_A8[0] = ship_rank_panel->state_24->target_C8[0];
    ship_rank_panel->state_24->current_A8[1] = ship_rank_panel->state_24->target_C8[1];
    ship_rank_panel->state_24->current_A8[2] = ship_rank_panel->state_24->target_C8[2];
    ship_rank_panel->state_24->current_A8[3] = ship_rank_panel->state_24->target_C8[3];
    ship_rank_panel->state_24->current_A8[4] = ship_rank_panel->state_24->target_C8[4];
    ship_rank_panel->state_24->current_A8[5] = ship_rank_panel->state_24->target_C8[5];
    ship_rank_panel->state_24->current_A8[6] = ship_rank_panel->state_24->target_C8[6];
    ship_rank_panel->state_24->current_A8[7] = ship_rank_panel->state_24->target_C8[7];
}

static inline void advance_bars(void)
{
    s32 i;

    for (i = 0; i < ship_rank_panel->state_24->count_94; i++) {
        ship_rank_panel->state_24->left_4C[i] += ship_rank_panel->state_24->step_A0;
    }
    for (i = ship_rank_panel->state_24->count_94; i < ship_rank_panel->state_24->count_94 * 2; i++) {
        ship_rank_panel->state_24->right_6C[i] += ship_rank_panel->state_24->step_9C;
    }
}

s32 ship_rank_panel_run(void)
{
    ShipRankPanelRunGlobal *global = ship_rank_panel;
    ShipRankPanelRunState *state = global->state_24;
    s32 count = state->count_94;
    s32 row = count - 3;
    s32 i;
    s32 third;

    switch (state->mode_01) {
    case 0:
        state->counter_04 = 0;
        break;
    case 0xA:
        state->rate_98 = (f32)(count * 25) / lbl_8034A550;
        ship_rank_panel->state_24->step_9C = lbl_8034A554;
        ship_rank_panel->state_24->step_A0 = lbl_8034A558;
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0xB;
        }
    case 0xB:
        ship_rank_panel->state_24->counter_04++;
        ship_rank_panel->state_24->value_8C -= ship_rank_panel->state_24->rate_98;
        third = ship_rank_panel->state_24->counter_04 / 3;
        if (ship_rank_panel->state_24->counter_04 % 3 == 0) {
            ship_rank_panel->state_24->flags_08 &= ~(1 << (third - 1));
        }
        if (ship_rank_panel->state_24->counter_04 < 12) {
            break;
        }
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0xC;
        }
        ship_rank_panel->state_24->flags_08 = -1;
        ship_rank_panel->state_24->value_8C = lbl_8034A55C;
        ship_rank_panel->state_24->value_90 = lbl_8034A560;
        for (i = 0; i < ship_rank_panel->state_24->count_94; i++) {
            ship_rank_panel->state_24->left_4C[i] = lbl_8034A564;
            ship_rank_panel->state_24->right_6C[i] = lbl_8034A564;
        }
        for (i = ship_rank_panel->state_24->count_94; i < 8; i++) {
            ship_rank_panel->state_24->left_4C[i] = lbl_8034A564;
            ship_rank_panel->state_24->right_6C[i] = lbl_8034A558;
        }
        ship_rank_panel_colours_all();
        copy_targets();
        ship_rank_panel->state_24->counter_04 = 0;
        break;
    case 0xC:
        state->counter_04++;
        advance_bars();
        if (ship_rank_panel->state_24->counter_04 >= 6) {
            if (ship_rank_panel != 0) {
                ship_rank_panel->state_24->mode_01 = 0;
            }
            ship_rank_panel->state_24->counter_04 = 0;
        }
        break;
    case 0xD:
        global->object_28->resource_18 = ship_rank_icons[row][1];
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0xE;
        }
        break;
    case 0xE:
        global->object_28->resource_18 = ship_rank_icons[row][2];
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0xF;
        }
        break;
    case 0xF:
        global->object_28->resource_18 = ship_rank_icons[row][3];
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0x10;
        }
        break;
    case 0x10:
        global->object_28->resource_18 = ship_rank_icons[row][0];
        if (ship_rank_panel != 0) {
            ship_rank_panel->state_24->mode_01 = 0;
        }
        ship_rank_panel_colours_all();
        copy_targets();
        break;
    }
    if (ship_rank_panel->state_24->done_00 == 0) {
        ship_rank_panel_draw_entries();
    }
    return 1;
}

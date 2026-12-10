typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef union Fn80130D30StateByte {
    u8 raw;
    s8 signed_value;
} Fn80130D30StateByte;

typedef struct Fn80130D30Payload {
    u8 pad_00;
    Fn80130D30StateByte state_01;
    u8 pad_02[0xA2];
    s16 selection_A4;
} Fn80130D30Payload;

typedef struct Fn80130D30State {
    u8 pad_00[0x24];
    Fn80130D30Payload *payload_24;
    void **resources_28;
} Fn80130D30State;

typedef struct Fn80130D30Resource {
    u8 pad_00[0x14];
    f32 field_14;
} Fn80130D30Resource;

typedef struct Fn80130D30DrawArg {
    void *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} Fn80130D30DrawArg;

extern Fn80130D30State *ship_rank_panel;
extern const f32 lbl_8034A564;
extern const double lbl_8034A568;
extern const f32 lbl_8034A570;
extern const f32 lbl_8034A574;

extern void ship_draw_sprite_group_context_f0(Fn80130D30DrawArg *arg);
extern void ship_rank_panel_draw_row_markers(void);

void ship_rank_panel_draw_entries(void) {
    Fn80130D30DrawArg arg;
    s32 i;

    for (i = 0; i < 7; i++) {
        switch (i) {
        case 2:
            ship_rank_panel_draw_row_markers();
            break;
        case 5:
            if (ship_rank_panel->payload_24->selection_A4 != -1) {
                arg.list = ship_rank_panel->resources_28[i];
                ((Fn80130D30Resource *)arg.list)->field_14 =
                    ship_rank_panel->payload_24->selection_A4 * 25 + 251;
                arg.field_04 = lbl_8034A574 * (f32)i + lbl_8034A570;
                arg.field_08 = lbl_8034A564;
                arg.flags = 0;
                arg.mode = 1;
                arg.field_14 = lbl_8034A564;
                arg.field_18 = lbl_8034A564;
                ship_draw_sprite_group_context_f0(&arg);
            }
            break;
        case 1:
            {
                u8 raw_state = ship_rank_panel->payload_24->state_01.raw;
                s8 state = ship_rank_panel->payload_24->state_01.signed_value;
                s32 disabled;

                if (state == 13 || (u8)(raw_state - 14) <= 1 || state == 16) {
                    disabled = 1;
                } else {
                    disabled = 0;
                }

                if (disabled == 0) {
                    arg.list = ship_rank_panel->resources_28[i];
                    arg.field_04 = lbl_8034A574 * (f32)i + lbl_8034A570;
                    arg.field_08 = lbl_8034A564;
                    arg.flags = 0;
                    arg.mode = 0;
                    arg.field_14 = lbl_8034A564;
                    arg.field_18 = lbl_8034A564;
                    ship_draw_sprite_group_context_f0(&arg);
                }
            }
            break;
        case 6:
            arg.list = ship_rank_panel->resources_28[i];
            arg.field_04 = lbl_8034A574 * (f32)i + lbl_8034A570;
            arg.field_08 = lbl_8034A564;
            arg.flags = 0;
            arg.mode = 0;
            arg.field_14 = lbl_8034A564;
            arg.field_18 = lbl_8034A564;
            break;
        case 3:
            break;
        case 0:
        case 4:
        default:
            arg.list = ship_rank_panel->resources_28[i];
            arg.field_04 = lbl_8034A574 * (f32)i + lbl_8034A570;
            arg.field_08 = lbl_8034A564;
            arg.flags = 0;
            arg.mode = 0;
            arg.field_14 = lbl_8034A564;
            arg.field_18 = lbl_8034A564;
            break;
        }

        if ((u32)(i - 1) > 2 && i != 5) {
            ship_draw_sprite_group_context_f0(&arg);
        }
    }
}

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80132128Arg {
    void *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} Fn80132128Arg;

typedef struct Fn80132128State {
    unsigned char pad_00[0x28];
    void **resources_28;
} Fn80132128State;

extern Fn80132128State *ship_choice_grid;
extern const f32 lbl_8034A580;
extern const f32 lbl_8034A590;

extern void ship_draw_sprite_group_context_f0(Fn80132128Arg *arg);

void ship_grid_panel_draw_two_entries(void) {
    s32 i;
    Fn80132128Arg arg;

    for (i = 0; i < 2; i++) {
        arg.list = ship_choice_grid->resources_28[i];
        arg.field_04 = lbl_8034A580;
        arg.field_08 = lbl_8034A590;
        arg.flags = 0;
        arg.mode = 0;
        arg.field_14 = lbl_8034A590;
        arg.field_18 = lbl_8034A590;
        ship_draw_sprite_group_context_f0(&arg);
    }
}

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct Fn8013360CArg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} Fn8013360CArg;

typedef struct Fn8013360CObject {
    u8 pad00[0x14];
    f32 field14;
    f32 field18;
} Fn8013360CObject;

typedef struct Fn8013360CState {
    u8 pad00[0x24];
    u8 *field24;
} Fn8013360CState;

extern void *ship_hud_sprites0;
extern Fn8013360CState *ship_menu_panel;
extern const f32 lbl_8034A648;
extern const f32 lbl_8034A64C;
extern const f32 lbl_8034A650;

extern void *sprite_file_find_group(void *arg0, s32 arg1);
extern void ship_draw_sprite_group_context_f4(Fn8013360CArg *arg0);

void ship_menu_panel_draw_state_icons(void) {
    s32 object_offset;
    s32 coordinate;
    s32 i;
    s32 state;
    Fn8013360CArg arg;

    coordinate = 0x86;
    object_offset = 0;
    for (i = 0; i < 3; i++) {
        arg.list = 0;
        state = *(s32 *)(ship_menu_panel->field24 + object_offset + 0x1C);

        switch (state) {
        case 0:
            arg.list = sprite_file_find_group(ship_hud_sprites0, 0x1F);
            break;
        case 1:
            arg.list = sprite_file_find_group(ship_hud_sprites0, 0x20);
            break;
        case 2:
            arg.list = sprite_file_find_group(ship_hud_sprites0, 0x21);
            break;
        case 3:
            arg.list = sprite_file_find_group(ship_hud_sprites0, 0x22);
            break;
        }

        if (arg.list != 0) {
            ((Fn8013360CObject *)arg.list)->field14 = (f32)coordinate;
            ((Fn8013360CObject *)arg.list)->field18 = lbl_8034A648;
            arg.field04 = lbl_8034A64C;
            arg.field08 = lbl_8034A650;
            arg.flags = 0;
            arg.mode = 0;
            arg.field14 = lbl_8034A650;
            arg.field18 = lbl_8034A650;
            ship_draw_sprite_group_context_f4(&arg);
        }

        object_offset += 4;
        coordinate += 0x1C;
    }
}

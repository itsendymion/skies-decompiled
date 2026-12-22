typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MenuPanelDrawAnchorMarkerPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3c;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 field_47;
    u8 field_48;
    u8 field_49;
    u8 field_4a;
    u8 field_4b;
    u8 field_4c;
    u8 field_4d;
    u8 field_4e;
    u8 field_4f;
    u8 field_50;
    u8 field_51;
    u8 field_52;
    u8 field_53;
    u16 field_54;
    u16 field_56;
} MenuPanelDrawAnchorMarkerPayload28;

typedef struct MenuPanelDrawAnchorMarkerPayload38 {
    f32 field_00;
    f32 field_04;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
    u32 field_10;
    f32 field_14;
} MenuPanelDrawAnchorMarkerPayload38;

typedef struct MenuPanelDrawAnchorMarkerTask {
    u8 pad_00[0x28];
    MenuPanelDrawAnchorMarkerPayload28 *payload28;
    u8 pad_2c[0x0c];
    MenuPanelDrawAnchorMarkerPayload38 *payload38;
} MenuPanelDrawAnchorMarkerTask;

typedef struct MenuPanelDrawAnchorMarkerEntry {
    void *field_00;
    u16 field_04;
    u16 field_06;
    u8 field_08[8];
} MenuPanelDrawAnchorMarkerEntry;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8F8;
extern const f32 lbl_8034B9FC;
extern char menu_resource_root[];
extern MenuPanelDrawAnchorMarkerEntry menu_anchor_marker_lists[];
extern f32 angle_sine_16bit(u16 value);
extern void menu_sprites_draw_run(void *arg0, void *arg1, void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);

void menu_panel_draw_anchor_marker(MenuPanelDrawAnchorMarkerTask *self) {
    if (self->payload38 == 0) {
        return;
    }

    switch (self->payload38->field_0a) {
    case 0:
        self->payload38->field_10 = 0;
        self->payload38->field_0c = 0;
        self->payload38->field_14 = lbl_8034B878;
        return;
    case 1:
        self->payload38->field_14 = lbl_8034B878;
        self->payload38->field_0a = 2;
        self->payload38->field_0c = 0;
    case 2:
        if (menu_anchor_marker_lists[self->payload38->field_08].field_06 != 0) {
            self->payload38->field_14 = lbl_8034B878 -
                lbl_8034B8F8 * angle_sine_16bit(self->payload38->field_0c);
            self->payload38->field_0c += 0x400;
            self->payload38->field_0c &= 0x7f00;
        }

        menu_sprites_draw_run(
            menu_resource_root + 8,
            menu_anchor_marker_lists[self->payload38->field_08].field_00,
            (void *)2,
            lbl_8034B9FC + self->payload28->field_00,
            lbl_8034B878,
            self->payload38->field_14,
            self->payload38);
    default:
        return;
    }
}

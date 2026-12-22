typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopDrawSelectionPanelTask ShopDrawSelectionPanelTask;

typedef struct ShopDrawSelectionPanelPayload24 {
    u8 mode;
    char pad_01[5];
    u16 selection;
    char pad_08[0x40];
    void (*callback)(ShopDrawSelectionPanelTask *);
} ShopDrawSelectionPanelPayload24;

typedef struct ShopDrawSelectionPanelPayload28 {
    f32 field_00;
    char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char pad_38[0x1c];
    u16 field_54;
} ShopDrawSelectionPanelPayload28;

struct ShopDrawSelectionPanelTask {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopDrawSelectionPanelPayload24 *payload24;
    ShopDrawSelectionPanelPayload28 *payload28;
};

typedef struct ShopDrawSelectionPanelTableEntry {
    void *field_00;
    void *field_04;
} ShopDrawSelectionPanelTableEntry;

extern char menu_resource_root[];
extern const f32 lbl_8034B878;

extern void panel_record_step(ShopDrawSelectionPanelPayload28 *payload);
extern void panel_record_update_corners(ShopDrawSelectionPanelPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void panel_record_empty_stub(ShopDrawSelectionPanelTask *task);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);

extern char shop_panel_constants[];
extern void menu_sprites_draw_placed_list(void *arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5,
                        void *arg6, u16 arg7);

void shop_draw_selection_panel(ShopDrawSelectionPanelTask *self) {
    void (*callback)(ShopDrawSelectionPanelTask *);
    f32 saved;
    char *resources = shop_panel_constants;
    ShopDrawSelectionPanelTableEntry *entries;
    ShopDrawSelectionPanelPayload24 *menu;
    ShopDrawSelectionPanelPayload28 *panel;

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        panel_record_update_corners(self->payload28);

        menu_sprites_draw_placed_list(menu_resource_root + 8, resources + 0xDE4, 1,
            self->payload28->field_00, self->payload28->field_34, lbl_8034B878,
            &self->payload28->field_24, self->payload24->selection);

        entries = (ShopDrawSelectionPanelTableEntry *)(resources + 0xE7C);
        menu = self->payload24;
        panel = self->payload28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            entries[menu->selection].field_00,
            entries[menu->selection].field_04,
            panel->field_00,
            panel->field_34,
            lbl_8034B878,
            &panel->field_24);

        menu_sprites_draw_run(
            menu_resource_root + 8,
            resources + 0xD94,
            (void *)1,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_2c);

        callback = self->payload24->callback;
        if (callback != 0) {
            saved = text_style_get_depth();
            text_colour_stack_push();
            callback(self);
            text_colour_stack_pop(1);
            text_style_set_depth(saved);
        }
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}

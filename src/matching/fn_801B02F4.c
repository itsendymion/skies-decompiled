typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B02F4Task Fn801B02F4Task;

typedef struct Fn801B02F4Payload24 {
    u8 mode;
    char pad_01[5];
    u16 selection;
    char pad_08[0x40];
    void (*callback)(Fn801B02F4Task *);
} Fn801B02F4Payload24;

typedef struct Fn801B02F4Payload28 {
    f32 field_00;
    char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char pad_38[0x1c];
    u16 field_54;
} Fn801B02F4Payload28;

struct Fn801B02F4Task {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    Fn801B02F4Payload24 *payload24;
    Fn801B02F4Payload28 *payload28;
};

typedef struct Fn801B02F4TableEntry {
    void *field_00;
    void *field_04;
} Fn801B02F4TableEntry;

extern char lbl_803082D0[];
extern const f32 lbl_8034B878;

extern void panel_record_step(Fn801B02F4Payload28 *payload);
extern void panel_record_update_corners(Fn801B02F4Payload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void panel_record_empty_stub(Fn801B02F4Task *task);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);

extern char lbl_802B6A18[];
extern void menu_sprites_draw_placed_list(void *arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5,
                        void *arg6, u16 arg7);

void shop_draw_selection_panel(Fn801B02F4Task *self) {
    void (*callback)(Fn801B02F4Task *);
    f32 saved;
    char *resources = lbl_802B6A18;
    Fn801B02F4TableEntry *entries;
    Fn801B02F4Payload24 *menu;
    Fn801B02F4Payload28 *panel;

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        panel_record_update_corners(self->payload28);

        menu_sprites_draw_placed_list(lbl_803082D0 + 8, resources + 0xDE4, 1,
            self->payload28->field_00, self->payload28->field_34, lbl_8034B878,
            &self->payload28->field_24, self->payload24->selection);

        entries = (Fn801B02F4TableEntry *)(resources + 0xE7C);
        menu = self->payload24;
        panel = self->payload28;
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            entries[menu->selection].field_00,
            entries[menu->selection].field_04,
            panel->field_00,
            panel->field_34,
            lbl_8034B878,
            &panel->field_24);

        menu_sprites_draw_run(
            lbl_803082D0 + 8,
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

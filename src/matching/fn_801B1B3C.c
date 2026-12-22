typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopDrawFiveRowPanelPayload24 {
    u8 mode;
} ShopDrawFiveRowPanelPayload24;

typedef struct ShopDrawFiveRowPanelPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x08];
    f32 field_1c;
    f32 field_20;
    u8 pad_24[0x10];
    f32 field_34;
    f32 field_38;
} ShopDrawFiveRowPanelPayload28;

typedef struct ShopDrawFiveRowPanelPayload30 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u16 field_14;
    u8 pad_16[0x02];
    u16 field_18;
    u16 field_1a;
    u16 field_1c;
    u8 field_1e;
    u8 field_1f;
} ShopDrawFiveRowPanelPayload30;

typedef struct ShopDrawFiveRowPanelPayload38 {
    f32 field_00;
    f32 field_04;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
} ShopDrawFiveRowPanelPayload38;

typedef struct ShopDrawFiveRowPanelTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    ShopDrawFiveRowPanelPayload24 *payload_24;
    ShopDrawFiveRowPanelPayload28 *payload_28;
    u32 field_2c;
    ShopDrawFiveRowPanelPayload30 *payload_30;
    u8 pad_34[0x04];
    ShopDrawFiveRowPanelPayload38 *payload_38;
} ShopDrawFiveRowPanelTask;

typedef struct ShopDrawFiveRowPanelEntry {
    void *field_00;
    void *field_04;
} ShopDrawFiveRowPanelEntry;

extern s32 reset_in_progress;
extern char menu_resource_root[];
extern const char shop_panel_constants[];
static const f32 lbl_8034B878 = 1.0f;
static const f32 lbl_8034B8A4 = 0.0f;
static const f32 lbl_8034B8D0 = 0.3f;
static const f32 lbl_8034B8F8 = 0.7f;
static const f32 lbl_8034B998 = -42.75f;
static const f32 lbl_8034B99C = 0.25f;

extern void panel_record_step(ShopDrawFiveRowPanelPayload28 *payload);
extern void menu_sprites_draw_run(void *arg0, const void *arg1, const void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);
extern void menu_sprites_draw_placed_list(void *arg0, const void *arg1, s32 arg2,
                        f32 arg3, f32 arg4, f32 arg5,
                        void *arg6, u8 arg7);
extern void panel_record_empty_stub(ShopDrawFiveRowPanelTask *task);
extern void menu_panel_draw_anchor_marker(ShopDrawFiveRowPanelTask *task);
extern void shop_draw_item_list_page(ShopDrawFiveRowPanelTask *task);
extern s32 shop_has_items(void);
extern u16 shop_item_count_by_category(u32 value);
extern f32 angle_cosine_16bit(s32 angle);

void shop_draw_five_row_panel(ShopDrawFiveRowPanelTask *self) {
    ShopDrawFiveRowPanelPayload30 *state;
    ShopDrawFiveRowPanelPayload28 *payload;
    void *renderer;
    const char *base;
    const ShopDrawFiveRowPanelEntry *entries;
    const ShopDrawFiveRowPanelEntry *loop_entries;
    f32 row_spacing;
    f32 row_position;
    s32 index;

    base = shop_panel_constants;

    if (reset_in_progress != 0) {
        self->state_19 = 0xff;
    }

    switch (self->state_19) {
    case 0:
    case 1:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        renderer = menu_resource_root + 8;
        menu_sprites_draw_run(
            renderer,
            base + 0x7d4,
            (void *)3,
            self->payload_28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload_28->field_04);

        row_position = self->payload_28->field_00 + lbl_8034B998;
        if (shop_has_items() != 0) {
            state = self->payload_30;
            entries = (const ShopDrawFiveRowPanelEntry *)(base + 0x8ec);
            menu_sprites_draw_run(
                renderer,
                entries[state->field_1c].field_00,
                entries[state->field_1c].field_04,
                row_position,
                lbl_8034B878,
                lbl_8034B878,
                &self->payload_28->field_04);

            row_spacing = lbl_8034B99C;
            loop_entries = (const ShopDrawFiveRowPanelEntry *)(base + 0x8ec);
            row_position -= row_spacing;
            for (index = 0; index < 5; index++) {
                if (self->payload_30->field_1c != index && shop_item_count_by_category((u16)index) != 0) {
                    menu_sprites_draw_run(
                        renderer,
                        loop_entries->field_00,
                        (void *)2,
                        row_position,
                        lbl_8034B8F8,
                        lbl_8034B878,
                        &self->payload_28->field_04);
                    row_position -= row_spacing;
                }
                loop_entries++;
            }
        } else {
            menu_sprites_draw_run(
                renderer,
                base + 0x8d8,
                (void *)1,
                row_position,
                lbl_8034B878,
                lbl_8034B878,
                &self->payload_28->field_04);
        }

        switch (self->state_19) {
        case 0:
            if (shop_has_items() != 0) {
                if (self->payload_38->field_0a == 0) {
                    self->payload_38->field_0a = 1;
                }
                self->payload_38->field_08 = 1;
                self->payload_38->field_00 =
                    self->payload_28->field_04 + self->payload_28->field_1c +
                    (f32)(self->payload_30->field_1c * 0x30);
                self->payload_38->field_04 =
                    self->payload_28->field_08 + self->payload_28->field_20;
            } else {
                self->payload_38->field_0a = 0;
            }
            break;
        case 1:
            self->payload_38->field_08 = 2;
            self->payload_38->field_00 = self->payload_28->field_04;
            self->payload_38->field_04 = self->payload_28->field_08;
            payload = self->payload_28;
            state = self->payload_30;
            if ((state->field_1f & 1) != 0 && state->field_1e != 0xff) {
                f32 angle = lbl_8034B8A4;
                if ((state->field_1f & 2) != 0) {
                    state->field_00 = payload->field_04 + state->field_08;
                    state->field_04 = payload->field_08 + state->field_0c;
                    state->field_10 = lbl_8034B8D0 *
                                      angle_cosine_16bit(state->field_14) +
                                      lbl_8034B878;
                    state->field_14 += 0x800;
                    angle = state->field_10;
                }
                menu_sprites_draw_placed_list(
                    renderer,
                    base + 0x4c,
                    1,
                    payload->field_00,
                    angle,
                    lbl_8034B878,
                    state,
                    state->field_1e);
            }
            break;
        }

        menu_panel_draw_anchor_marker(self);
        shop_draw_item_list_page(self);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags_18 |= 0x40;
        break;
    }
}

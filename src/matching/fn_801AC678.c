typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct DiscoveryListWindowTaskPayload24 {
    u8 mode;
} DiscoveryListWindowTaskPayload24;

typedef struct DiscoveryListWindowTaskPayload28 {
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
    u8 pad_3c[0x04];
    u8 field_40;
} DiscoveryListWindowTaskPayload28;

typedef struct DiscoveryListWindowTaskPayload30 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u16 field_14;
    u8 pad_16[0x02];
    u16 field_18;
    u16 field_1a;
    u8 pad_1c[0x02];
    u8 field_1e;
    u8 field_1f;
} DiscoveryListWindowTaskPayload30;

typedef struct DiscoveryListWindowTaskPayload38 {
    f32 field_00;
    f32 field_04;
    u16 field_08;
} DiscoveryListWindowTaskPayload38;

typedef struct DiscoveryListWindowTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    DiscoveryListWindowTaskPayload24 *payload_24;
    DiscoveryListWindowTaskPayload28 *payload_28;
    u32 field_2c;
    DiscoveryListWindowTaskPayload30 *payload_30;
    u8 pad_34[0x04];
    DiscoveryListWindowTaskPayload38 *payload_38;
} DiscoveryListWindowTaskTask;

typedef struct DiscoveryListWindowTaskState {
    u8 pad_00[0x04];
    u16 field_04;
    u16 field_06;
} DiscoveryListWindowTaskState;

typedef struct DiscoveryListWindowTaskRoot {
    u8 pad_00[0x2c];
    DiscoveryListWindowTaskState *state_2c;
} DiscoveryListWindowTaskRoot;

extern char menu_resource_root[];
extern char discovery_list_window_sprites[];
extern char shop_list_cursor_sprite[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B8D0;
extern DiscoveryListWindowTaskRoot *shop_screen_task;

extern void panel_record_step(DiscoveryListWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(void *arg0, void *arg1, void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);
extern void menu_sprites_draw_placed_list(void *arg0, void *arg1, int arg2,
                        f32 arg3, f32 arg4, f32 arg5,
                        void *arg6, u8 arg7);
extern void panel_record_empty_stub(void);
extern void menu_panel_draw_anchor_marker(DiscoveryListWindowTaskTask *task);
extern void discovery_list_draw_page(DiscoveryListWindowTaskTask *task);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(int amount);
extern void text_colour_stack_push(void);
extern f32 angle_cosine_16bit(int angle);

#pragma fp_contract on
void discovery_list_window_task(DiscoveryListWindowTaskTask *self) {
    DiscoveryListWindowTaskPayload30 *state;
    DiscoveryListWindowTaskPayload28 *payload;
    void *renderer;
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        renderer = menu_resource_root + 8;
        menu_sprites_draw_run(
            renderer,
            discovery_list_window_sprites,
            (void *)4,
            self->payload_28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload_28->field_04);

        if (shop_screen_task->state_2c->field_06 != 0) {
            state = self->payload_30;
            payload = self->payload_28;
            if ((state->field_1f & 1) != 0 && state->field_1e != 0xff) {
                f32 sine = lbl_8034B8A4;

                if ((state->field_1f & 2) != 0) {
                    state->field_00 = payload->field_04 + state->field_08;
                    state->field_04 = payload->field_08 + state->field_0c;
                    state->field_10 = lbl_8034B8D0 *
                                      angle_cosine_16bit(state->field_14) +
                                      lbl_8034B878;
                    state->field_14 += 0x800;
                    sine = state->field_10;
                }

                menu_sprites_draw_placed_list(
                    renderer,
                    shop_list_cursor_sprite,
                    1,
                    payload->field_00,
                    sine,
                    lbl_8034B878,
                    state,
                    state->field_1e);
            }
        }

        if (shop_screen_task->state_2c->field_04 != 0) {
            self->payload_38->field_08 = 2;
            self->payload_38->field_00 = self->payload_28->field_04;
            self->payload_38->field_04 = self->payload_28->field_08;
            menu_panel_draw_anchor_marker(self);
        }

        saved = text_style_get_depth();
        text_colour_stack_push();
        discovery_list_draw_page(self);
        text_style_set_depth(lbl_8034B8B4 + self->payload_28->field_00);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags_18 |= 0x40;
        break;
    }
}
#pragma fp_contract reset

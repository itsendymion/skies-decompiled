typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801B6420Pair {
    void *data;
    void *extra;
} Fn801B6420Pair;

typedef struct Fn801B6420DataEntry {
    f32 field_00;
    f32 field_04;
} Fn801B6420DataEntry;

typedef struct Fn801B6420Payload24 {
    u8 mode;
} Fn801B6420Payload24;

typedef struct Fn801B6420Payload28 {
    f32 field_00;
    char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char pad_38[0x14];
    void *field_4c;
    char pad_50[0x4];
    u16 field_54;
    u16 field_56;
} Fn801B6420Payload28;

typedef struct Fn801B6420 {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    Fn801B6420Payload24 *payload24;
    Fn801B6420Payload28 *payload28;
} Fn801B6420;

extern Fn801B6420Pair lbl_802B6DA0[];
extern char lbl_802B6D8C[];
extern Fn801B6420DataEntry lbl_802EC01C[];
extern char lbl_803082D0[];
extern s32 reset_in_progress;
extern f32 lbl_8034B878;
extern f32 lbl_8034B8B0;
extern f32 lbl_8034B8B4;

extern void panel_record_step(Fn801B6420Payload28 *arg0);
extern void panel_record_update_corners(Fn801B6420Payload28 *arg0);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void panel_record_empty_stub(Fn801B6420 *arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);

/* Description window task callback: animates its panel record, draws the
 * frame items and the text pointer at +0x4C; state 0xFF finishes the task.
 */
void shop_description_window_task(Fn801B6420 *self) {
    Fn801B6420Payload28 *payload;
    f32 saved;
    s32 x;
    s32 y;

    if (reset_in_progress != 0) {
        self->state19 = 0xff;
    }

    switch (self->state19) {
    case 0:
    case 0xfe:
        /* mode 1: window hidden */
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        panel_record_update_corners(self->payload28);

        payload = self->payload28;
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            lbl_802B6DA0[payload->field_54].data,
            lbl_802B6DA0[payload->field_54].extra,
            payload->field_00,
            payload->field_34,
            lbl_8034B878,
            &payload->field_24);

        payload = self->payload28;
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            lbl_802B6D8C,
            (void *)1,
            payload->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &payload->field_2c);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_style_set_depth(lbl_8034B8B4 + self->payload28->field_00);

        payload = self->payload28;
        x = (s32)(payload->field_24 + lbl_802EC01C[payload->field_56].field_04);
        y = (s32)(lbl_8034B8B0 + payload->field_28);
        text_queue_at_position(x, y, payload->field_4c);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}

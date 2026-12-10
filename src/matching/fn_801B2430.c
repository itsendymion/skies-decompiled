typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B2430Payload24 {
    u8 mode;
} Fn801B2430Payload24;

typedef struct Fn801B2430Payload28 {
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
    u8 pad_3c[0x10];
    void *field_4c;
} Fn801B2430Payload28;

typedef struct Fn801B2430Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    Fn801B2430Payload24 *payload24;
    Fn801B2430Payload28 *payload28;
} Fn801B2430Task;

typedef struct Fn801B2430Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn801B2430Vector;

typedef struct Fn801B2430RootData {
    u8 pad_00[0x11c];
    void *field_11c;
    void *field_120;
} Fn801B2430RootData;

typedef struct Fn801B2430Root {
    u8 pad_00[0x24];
    Fn801B2430RootData *field_24;
} Fn801B2430Root;

extern int reset_in_progress;
extern char lbl_803082D0[];
extern char lbl_802B6DF8[];
extern void *lbl_802EC04C[];
extern Fn801B2430Root *shop_screen_task;
static const f32 lbl_8034B878 = 1.0f;
static const f32 lbl_8034B8BC = 84.0f;
static const f32 lbl_8034B8B4 = -27.5f;
static const f32 lbl_8034B898 = 20.0f;
static const f32 lbl_8034B908 = 5.0f;
static const f32 lbl_8034B9B0 = 32.0f;
static const f32 lbl_8034B9B4 = 97.0f;
static const f32 lbl_8034B9B8 = 7.0f;
static const f32 lbl_8034B9BC = -32.0f;
static const f32 lbl_8034B9C0 = 34.0f;
static const f32 lbl_8034B9C4 = -31.5f;

extern void panel_record_step(Fn801B2430Payload28 *payload);
extern void menu_sprites_draw_run(void *arg0, void *arg1, void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);
extern void panel_record_empty_stub(Fn801B2430Task *task);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *data);
extern void menu_draw_number_sprites(Fn801B2430Vector *vector, s32 first, s32 second,
                        void *object, f32 value);

void shop_draw_price_panel(Fn801B2430Task *self) {
    f32 saved;
    Fn801B2430Vector vector;

    if (reset_in_progress != 0) {
        self->state_19 = 0xff;
    }

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            lbl_802B6DF8,
            (void *)4,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_04);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_style_set_depth(lbl_8034B8B4 + self->payload28->field_00);
        text_queue_at_position(
            (s32)(lbl_8034B898 + self->payload28->field_04),
            (s32)(lbl_8034B908 + self->payload28->field_08),
            self->payload28->field_4c);
        text_queue_at_position(
            (s32)(lbl_8034B898 + self->payload28->field_04),
            (s32)(lbl_8034B9B0 + self->payload28->field_08),
            lbl_802EC04C[5]);
        text_colour_stack_pop(1);

        vector.x = self->payload28->field_04 + self->payload28->field_1c +
                   lbl_8034B9B4 + lbl_8034B8BC;
        vector.y = self->payload28->field_08 - self->payload28->field_20 +
                   lbl_8034B9B8;
        vector.z = self->payload28->field_00 + lbl_8034B9BC;
        menu_draw_number_sprites(&vector, 0, 8, shop_screen_task->field_24->field_11c,
                    self->payload28->field_34);

        vector.y = self->payload28->field_08 - self->payload28->field_20 +
                   lbl_8034B9C0;
        vector.z = self->payload28->field_00 + lbl_8034B9C4;
        menu_draw_number_sprites(&vector, 0, 8, shop_screen_task->field_24->field_120,
                    self->payload28->field_34);

        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags_18 |= 0x40;
        break;
    }
}

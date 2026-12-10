typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801ACE70Payload24 {
    u8 mode;
    u8 pad_01[0x0f];
    u32 field_10;
} Fn801ACE70Payload24;

typedef struct Fn801ACE70Payload28 {
    f32 field_00;
    u8 pad_04[0x20];
    f32 field_24;
    u8 pad_28[0x0c];
    f32 field_34;
    u8 pad_38[0x1c];
    u16 field_54;
} Fn801ACE70Payload28;

typedef struct Fn801ACE70Object {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    Fn801ACE70Payload24 *payload_24;
    Fn801ACE70Payload28 *payload_28;
    Fn801ACE70Payload28 *payload_2c;
} Fn801ACE70Object;

typedef struct Fn801ACE70TableEntry {
    void *field_00;
    void *field_04;
} Fn801ACE70TableEntry;

extern char lbl_803082D0[];
extern Fn801ACE70TableEntry lbl_802B7B64[];
extern Fn801ACE70TableEntry lbl_802B7B94[];
extern const f32 lbl_8034B878;

extern void panel_record_step(Fn801ACE70Payload28 *payload);
extern void panel_record_update_corners(Fn801ACE70Payload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(int amount);
extern void text_colour_stack_push(void);
extern void shop_draw_equipment_comparison(Fn801ACE70Object *self);
extern int menu_input_fires(void *manager, int slot);
extern void menu_sound_play(int index);
extern void panel_record_empty_stub(void);

void shop_equipment_comparison_task(Fn801ACE70Object *self) {
    Fn801ACE70Payload28 *payload;
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        panel_record_step(self->payload_2c);
        panel_record_update_corners(self->payload_28);
        panel_record_update_corners(self->payload_2c);

        payload = self->payload_28;
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            lbl_802B7B64[payload->field_54].field_00,
            lbl_802B7B64[payload->field_54].field_04,
            payload->field_00,
            payload->field_34,
            lbl_8034B878,
            &payload->field_24);

        payload = self->payload_2c;
        menu_sprites_draw_run(
            lbl_803082D0 + 8,
            lbl_802B7B94[payload->field_54].field_00,
            lbl_802B7B94[payload->field_54].field_04,
            payload->field_00,
            payload->field_34,
            lbl_8034B878,
            &payload->field_24);

        saved = text_style_get_depth();
        text_colour_stack_push();
        shop_draw_equipment_comparison(self);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);

        switch ((int)self->payload_28->field_54) {
        case 1:
            if (menu_input_fires(0, 10) != 0) {
                self->payload_24->field_10 += 1;
                self->payload_24->field_10 =
                    self->payload_24->field_10 & 1;
                menu_sound_play(4);
            }
            break;
        }
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags_18 |= 0x40;
        break;
    }
}

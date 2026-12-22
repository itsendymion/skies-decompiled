typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct SaveDisplayDrawSixItemRowPayload24 {
    u8 field_00;
    u8 pad_01[6];
    u8 field_07;
} SaveDisplayDrawSixItemRowPayload24;

typedef struct SaveDisplayDrawSixItemRowParentPayload {
    u8 pad_00[0x07];
    u8 field_07;
    u8 pad_08[0x10];
    f32 field_18;
} SaveDisplayDrawSixItemRowParentPayload;

typedef struct SaveDisplayDrawSixItemRowPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x13];
    u16 field_54;
} SaveDisplayDrawSixItemRowPayload28;

typedef struct SaveDisplayDrawSixItemRowParent {
    u8 pad_00[0x24];
    SaveDisplayDrawSixItemRowParentPayload *payload_24;
} SaveDisplayDrawSixItemRowParent;

typedef struct SaveDisplayDrawSixItemRowObject {
    u8 pad_00[0x08];
    SaveDisplayDrawSixItemRowParent *parent;
    u8 pad_0c[0x0c];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    SaveDisplayDrawSixItemRowPayload24 *payload_24;
    SaveDisplayDrawSixItemRowPayload28 *payload_28;
} SaveDisplayDrawSixItemRowObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B718;
extern const f32 lbl_8034B71C;
extern const f32 lbl_8034B720;
extern char menu_resource_root[];
extern char save_slot_row_sprites[];

extern void panel_record_step(SaveDisplayDrawSixItemRowPayload28 *payload);
extern int panel_record_is_animating(SaveDisplayDrawSixItemRowPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_pop(int amount);
extern void text_colour_stack_push(void);
extern void save_display_draw_slot_row_text(SaveDisplayDrawSixItemRowObject *object);

void save_display_draw_six_item_row(SaveDisplayDrawSixItemRowObject *self) {
    SaveDisplayDrawSixItemRowParent *parent = self->parent;
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->field_00 == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        if (lbl_8034B718 < self->payload_28->field_08 &&
            self->payload_28->field_08 < lbl_8034B71C) {
            if (panel_record_is_animating(self->payload_28) == 0 &&
                self->payload_28->field_54 == parent->payload_24->field_07) {
                self->payload_28->field_34 = lbl_8034B6B4;
            } else {
                self->payload_28->field_34 = lbl_8034B720;
            }

            menu_sprites_draw_run(
                menu_resource_root + 8,
                save_slot_row_sprites,
                (void *)6,
                self->payload_28->field_00,
                self->payload_28->field_34 * self->parent->payload_24->field_18,
                lbl_8034B6B4,
                &self->payload_28->field_04);
            text_colour_stack_push();
            saved = text_style_get_depth();
            save_display_draw_slot_row_text(self);
            text_style_set_depth(saved);
            text_colour_stack_pop(1);
        }
        break;
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}

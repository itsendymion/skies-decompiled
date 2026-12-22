typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayDrawChoiceBoxScale {
    unsigned char pad_00[0x18];
    f32 field_18;
} SaveDisplayDrawChoiceBoxScale;

typedef struct SaveDisplayDrawChoiceBoxParent {
    unsigned char pad_00[0x24];
    SaveDisplayDrawChoiceBoxScale *scale_24;
} SaveDisplayDrawChoiceBoxParent;

typedef struct SaveDisplayDrawChoiceBoxPayload24 {
    u8 mode;
} SaveDisplayDrawChoiceBoxPayload24;

typedef struct SaveDisplayDrawChoiceBoxPayload28 {
    f32 field_00;
    f32 width;
    unsigned char pad_08[0x1c];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    unsigned char pad_38[0x14];
    void *field_4c;
    u8 pad_50[4];
    unsigned short selector;
} SaveDisplayDrawChoiceBoxPayload28;

typedef struct SaveDisplayDrawChoiceBoxRecord {
    unsigned char pad_00[0x08];
    SaveDisplayDrawChoiceBoxParent *parent_08;
    unsigned char pad_0c[0x0c];
    u8 flags_18;
    u8 state_19;
    unsigned char pad_1a[0x0a];
    SaveDisplayDrawChoiceBoxPayload24 *payload_24;
    SaveDisplayDrawChoiceBoxPayload28 *payload_28;
} SaveDisplayDrawChoiceBoxRecord;

extern char save_text_window_sprites[];
typedef struct DrawChoice { void *resource; void *flags; } DrawChoice;
extern int memory_card_probe_status(unsigned short selector);
extern const f32 lbl_8034B790, lbl_8034B794;
extern char menu_resource_root[];

extern void panel_record_step(SaveDisplayDrawChoiceBoxPayload28 *arg0);
extern void panel_record_update_corners(SaveDisplayDrawChoiceBoxPayload28 *arg0);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);

void save_display_draw_choice_box(SaveDisplayDrawChoiceBoxRecord *self) {
    SaveDisplayDrawChoiceBoxPayload28 *payload;
    f32 x;
    f32 y;
    f32 saved;
    char *resources = save_text_window_sprites;
    void *renderer;
    DrawChoice (*choices)[2];
    f32 *position;
    s32 status;
    unsigned int enabled;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        panel_record_update_corners(self->payload_28);

        payload = self->payload_28;
        if (payload->width > lbl_8034B790) {
            renderer = menu_resource_root + 8;
            menu_sprites_draw_run(renderer, resources + 0xA0, (void *)1, payload->field_00, 1.0f, 1.0f,
                        &payload->field_2c);

            payload = self->payload_28;
            menu_sprites_draw_run(renderer, resources + 0x64, (void *)3, payload->field_00,
                        payload->field_34 * self->parent_08->scale_24->field_18, 1.0f,
                        &payload->field_24);

            status = memory_card_probe_status(self->payload_28->selector);
            if (status == 0 || status == 5) {
                enabled = 1;
                self->payload_28->field_34 = 1.0f;
            } else {
                enabled = 0;
                self->payload_28->field_34 = lbl_8034B794;
            }
            {
                SaveDisplayDrawChoiceBoxPayload28 *current = self->payload_28;

                choices = (DrawChoice (*)[2])(resources + 0x12C);
                position = &current->field_24;
                menu_sprites_draw_run(renderer, choices[current->selector][enabled].resource,
                            choices[current->selector][enabled].flags, current->field_00,
                            self->parent_08->scale_24->field_18 *
                                (enabled ? current->field_34 : lbl_8034B794 * current->field_34),
                            1.0f, position);
            }

            saved = text_style_get_depth();
            payload = self->payload_28;
            y = 19.0f + payload->field_28;
            x = 90.0f + payload->field_24;
            if (payload->field_4c != 0) {
                text_colour_stack_push();
                text_style_set_colour(0xff201008);
                text_style_set_depth(-27.5f + self->payload_28->field_00);
                text_queue_at_position((s32)x, (s32)y, self->payload_28->field_4c);
                text_colour_stack_pop(1);
            }
            text_style_set_depth(saved);
        }
        break;
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}

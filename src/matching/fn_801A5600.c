typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct SaveDisplayDrawSlotRowTextPayload {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x28];
    f32 field_34;
    u8 pad_38[0x1c];
    u16 field_54;
} SaveDisplayDrawSlotRowTextPayload;

typedef struct SaveDisplayDrawSlotRowTextParentPayload {
    u8 pad_00[0x18];
    f32 field_18;
} SaveDisplayDrawSlotRowTextParentPayload;

typedef struct SaveDisplayDrawSlotRowTextParent {
    u8 pad_00[0x24];
    SaveDisplayDrawSlotRowTextParentPayload *payload_24;
} SaveDisplayDrawSlotRowTextParent;

typedef struct SaveDisplayDrawSlotRowTextObject {
    u8 pad_00[0x08];
    SaveDisplayDrawSlotRowTextParent *parent;
    u8 pad_0c[0x1c];
    SaveDisplayDrawSlotRowTextPayload *payload_28;
} SaveDisplayDrawSlotRowTextObject;

extern const f32 lbl_8034B714;
extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B724;
extern const f32 lbl_8034B728;
extern char save_slot_messages[];
extern char menu_resource_root[];
extern char save_file_number_sprites[];

extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void menu_sprites_draw_placed_list(void *arg0, void *arg1, s32 arg2,
                        f32 arg3, f32 arg4, f32 arg5,
                        void *arg6, u16 arg7);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void save_display_draw_slot_status(SaveDisplayDrawSlotRowTextObject *object, s32 *entry);

void save_display_draw_slot_row_text(SaveDisplayDrawSlotRowTextObject *self) {
    char *messages = save_slot_messages;
    s32 *entry;
    SaveDisplayDrawSlotRowTextParent *parent = self->parent;
    SaveDisplayDrawSlotRowTextParentPayload *parent_payload;

    entry = (s32 *)((u8 *)parent->payload_24 + self->payload_28->field_54 * 0x2c + 0x20);

    text_style_set_depth(lbl_8034B714 + self->payload_28->field_00);
    text_style_set_colour(0xff201008);
    parent_payload = self->parent->payload_24;
    menu_sprites_draw_placed_list(
        menu_resource_root + 8,
        save_file_number_sprites,
        1,
        self->payload_28->field_00,
        self->payload_28->field_34 * parent_payload->field_18,
        lbl_8034B6B4,
        &self->payload_28->field_04,
        self->payload_28->field_54);

    switch (*entry) {
    case 0:
        if (((u8 *)parent->payload_24)[1] == 0) {
            text_queue_at_position(
                (s32)(lbl_8034B724 + self->payload_28->field_04),
                (s32)(lbl_8034B728 + self->payload_28->field_08),
                messages + 0x38);
        } else {
            text_queue_at_position(
                (s32)(lbl_8034B724 + self->payload_28->field_04),
                (s32)(lbl_8034B728 + self->payload_28->field_08),
                messages + 0x8c);
        }
        break;
    case 1:
        save_display_draw_slot_status(self, entry);
        break;
    case 2:
        text_queue_at_position(
            (s32)(lbl_8034B724 + self->payload_28->field_04),
            (s32)(lbl_8034B728 + self->payload_28->field_08),
            messages + 0x44);
        break;
    case 3:
        if (((u8 *)parent->payload_24)[1] == 0) {
            text_queue_at_position(
                (s32)(lbl_8034B724 + self->payload_28->field_04),
                (s32)(lbl_8034B728 + self->payload_28->field_08),
                messages + 0x5c);
        } else {
            text_queue_at_position(
                (s32)(lbl_8034B724 + self->payload_28->field_04),
                (s32)(lbl_8034B728 + self->payload_28->field_08),
                messages + 0x8c);
        }
        break;
    case 4:
        text_queue_at_position(
            (s32)(lbl_8034B724 + self->payload_28->field_04),
            (s32)(lbl_8034B728 + self->payload_28->field_08),
            messages + 0x74);
        break;
    }
}

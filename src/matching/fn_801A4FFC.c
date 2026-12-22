typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct SaveDisplayFrameTaskParentPayload {
    u8 pad_00[0x1c];
    f32 field_1c;
} SaveDisplayFrameTaskParentPayload;

typedef struct SaveDisplayFrameTaskParent {
    u8 pad_00[0x24];
    SaveDisplayFrameTaskParentPayload *payload_24;
} SaveDisplayFrameTaskParent;

typedef struct SaveDisplayFrameTaskPayload24 {
    u8 mode;
} SaveDisplayFrameTaskPayload24;

typedef struct SaveDisplayFrameTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x10];
    f32 field_1c;
    f32 field_20;
    u8 pad_24[0x04];
    f32 field_28;
    u8 pad_2c[0x08];
    f32 field_34;
    u8 pad_38[0x1c];
    u16 field_54;
} SaveDisplayFrameTaskPayload28;

typedef struct SaveDisplayFrameTaskObject {
    u8 pad_00[0x08];
    SaveDisplayFrameTaskParent *parent_08;
    u8 pad_0c[0x0c];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    SaveDisplayFrameTaskPayload24 *payload_24;
    SaveDisplayFrameTaskPayload28 *payload_28;
} SaveDisplayFrameTaskObject;

typedef struct SaveDisplayFrameTaskResourceEntry {
    void *field_00;
    void *field_04;
} SaveDisplayFrameTaskResourceEntry;

typedef struct SaveDisplayFrameTaskEvent {
    void *resource;
    void *owner;
    u32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
} SaveDisplayFrameTaskEvent;

typedef struct SaveDisplayFrameTaskRoot {
    u8 pad_00[0x08];
    void *field_08;
    u8 pad_0c[0x14];
    void *resource_20;
} SaveDisplayFrameTaskRoot;

extern SaveDisplayFrameTaskRoot menu_resource_root;
extern SaveDisplayFrameTaskResourceEntry save_frame_sprite_lists[];
static const f32 lbl_8034B6B4 = 1.0f;
static const f32 lbl_8034B6F0 = 30.0f;
static const f32 lbl_8034B6F4 = 52.0f;
static const f32 lbl_8034B6F8 = 19.0f;
static const f32 lbl_8034B6FC = -32.5f;

extern void panel_record_step(SaveDisplayFrameTaskPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void *sprite_file_find_group(void *table, u32 index);
extern void menu_sprites_draw_list_scaled_rotated(SaveDisplayFrameTaskEvent *event);

void save_display_frame_task(SaveDisplayFrameTaskObject *self) {
    SaveDisplayFrameTaskParent *parent = self->parent_08;
    SaveDisplayFrameTaskEvent event;

    switch (self->state_19) {
    case 0:
    case 1:
        self->payload_28->field_1c =
            lbl_8034B6F0 * parent->payload_24->field_1c;
        if (parent->payload_24->field_1c >= lbl_8034B6B4) {
            self->state_19 = 0;
        }

        panel_record_step(self->payload_28);
        menu_sprites_draw_run(
            &menu_resource_root.field_08,
            save_frame_sprite_lists[self->payload_28->field_54].field_00,
            save_frame_sprite_lists[self->payload_28->field_54].field_04,
            self->payload_28->field_00,
            self->payload_28->field_34,
            lbl_8034B6B4,
            &self->payload_28->field_04);

        if (self->payload_28->field_54 != 0) {
            event.field_08 = 0xff0080ff;
            event.field_28 = 9;
        } else {
            event.field_08 = 0;
            event.field_28 = 1;
        }
        event.resource = sprite_file_find_group(menu_resource_root.resource_20, 0x1d);
        event.owner = menu_resource_root.field_08;
        event.field_0c = lbl_8034B6F4 + self->payload_28->field_04;
        event.field_10 = lbl_8034B6F8 + self->payload_28->field_08;
        event.field_14 = lbl_8034B6FC + self->payload_28->field_00;
        event.field_18 = lbl_8034B6B4;
        event.field_1c = lbl_8034B6B4;
        event.field_20 = self->payload_28->field_1c;
        event.field_24 = lbl_8034B6B4;
        event.field_2a = 0;
        menu_sprites_draw_list_scaled_rotated(&event);
        break;
    case 0xfe:
        break;
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}

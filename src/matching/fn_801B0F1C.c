typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShopItemCountLineTaskPayload24 {
    u8 mode;
} ShopItemCountLineTaskPayload24;

typedef struct ShopItemCountLineTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x40];
    void *field_4c;
} ShopItemCountLineTaskPayload28;

typedef struct ShopItemCountLineTaskEntry {
    u8 pad_00[0x6];
    u16 value_06;
    u8 pad_08;
    u8 field_09;
} ShopItemCountLineTaskEntry;

typedef struct ShopItemCountLineTaskRoot {
    u8 pad_00[0x24];
    ShopItemCountLineTaskEntry *entries;
} ShopItemCountLineTaskRoot;

typedef struct ShopItemCountLineTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    ShopItemCountLineTaskPayload24 *payload_24;
    ShopItemCountLineTaskPayload28 *payload_28;
} ShopItemCountLineTaskTask;

extern char menu_resource_root[];
extern char shop_item_count_sprites[];
__declspec(section ".sdata2") extern char shop_draw_item_list_page_text[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B898;
extern const f32 lbl_8034B97C;
extern const f32 lbl_8034B980;
extern const f32 lbl_8034B8E0;
extern ShopItemCountLineTaskRoot *shop_screen_task;

extern void panel_record_step(ShopItemCountLineTaskPayload28 *payload);
extern void menu_sprites_draw_run(void *arg0, void *arg1, void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);
extern void menu_draw_item_icon(void *arg0, f32 *arg1, s16 arg2, f32 arg3,
                        s16 arg4, s16 arg5, s16 arg6);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *data);
extern void text_queue_number(s32 x, s32 y, s32 data, s32 arg3);
extern void panel_record_empty_stub(void);

void shop_item_count_line_task(ShopItemCountLineTaskTask *self) {
    ShopItemCountLineTaskPayload28 *payload;
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_item_count_sprites,
            (void *)4,
            self->payload_28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload_28->field_04);

        menu_draw_item_icon(
            self->payload_28,
            &self->payload_28->field_04,
            (s16)shop_screen_task->entries->value_06,
            lbl_8034B878,
            -1,
            0x18,
            0x14);

        text_style_set_depth(lbl_8034B8B4 + self->payload_28->field_00);
        text_queue_at_position(
            (s32)(lbl_8034B97C + self->payload_28->field_04),
            (s32)(lbl_8034B898 + self->payload_28->field_08),
            self->payload_28->field_4c);
        payload = self->payload_28;
        text_queue_at_position(
            (s32)(lbl_8034B980 + payload->field_04),
            (s32)(lbl_8034B898 + payload->field_08),
            shop_draw_item_list_page_text);
        text_queue_number(
            (s32)(lbl_8034B8E0 + self->payload_28->field_04),
            (s32)(lbl_8034B898 + self->payload_28->field_08),
            shop_screen_task->entries->field_09,
            0xC002);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags_18 |= 0x40;
        break;
    }
}

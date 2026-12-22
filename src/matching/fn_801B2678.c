typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopPricePanelCreateTask ShopPricePanelCreateTask;

typedef struct ShopPricePanelCreatePayload24 {
    u8 mode;
} ShopPricePanelCreatePayload24;

typedef struct ShopPricePanelCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x10];
    void *field_4c;
    u8 pad_50[0x04];
    u16 field_54;
} ShopPricePanelCreatePayload28;

struct ShopPricePanelCreateTask {
    u8 pad_00[0x24];
    ShopPricePanelCreatePayload24 *payload24;
    ShopPricePanelCreatePayload28 *payload28;
    void *field_2c;
};

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B994;
extern const f32 lbl_8034B9C8;
extern const f32 lbl_8034B9CC;
extern void *shop_panel_texts[];

extern ShopPricePanelCreateTask *task_create_after_parent(
    ShopPricePanelCreateTask *parent,
    void (*callback)(ShopPricePanelCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_draw_price_panel(ShopPricePanelCreateTask *task);
extern void panel_record_reset_to_lower(ShopPricePanelCreatePayload28 *payload);

ShopPricePanelCreateTask *shop_price_panel_create(ShopPricePanelCreateTask *parent, u16 selector) {
    ShopPricePanelCreateTask *task;

    task = task_create_after_parent(parent, shop_draw_price_panel);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload28->field_00 = lbl_8034B994;
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->field_2c = 0;
    task->payload28->field_54 = 0;
    task->payload24->mode = 0;
    task->payload28->field_04 = lbl_8034B9C8;
    task->payload28->field_0c = lbl_8034B9C8;
    task->payload28->field_08 = lbl_8034B9CC;
    task->payload28->field_10 = lbl_8034B9CC;
    if (selector == 0) {
        task->payload28->field_4c = shop_panel_texts[3];
    } else {
        task->payload28->field_4c = shop_panel_texts[4];
    }
    panel_record_reset_to_lower(task->payload28);
    return task;
}

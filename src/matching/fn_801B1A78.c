typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopItemDetailPanelCreateTask ShopItemDetailPanelCreateTask;
typedef struct ShopItemDetailPanelCreatePayload24 ShopItemDetailPanelCreatePayload24;
typedef struct ShopItemDetailPanelCreatePayload28 ShopItemDetailPanelCreatePayload28;

struct ShopItemDetailPanelCreateTask {
    u8 pad_00[0x24];
    ShopItemDetailPanelCreatePayload24 *payload24;
    ShopItemDetailPanelCreatePayload28 *payload28;
    void *field_2c;
};

struct ShopItemDetailPanelCreatePayload24 {
    u8 mode;
};

struct ShopItemDetailPanelCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x16];
    u16 field_52;
    u16 field_54;
};

extern const f32 lbl_8034B8E4;
extern const f32 lbl_8034B990;
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B994;

extern ShopItemDetailPanelCreateTask *task_create_after_parent(ShopItemDetailPanelCreateTask *parent,
                                   void (*callback)(ShopItemDetailPanelCreateTask *));
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_item_detail_panel(ShopItemDetailPanelCreateTask *task);

ShopItemDetailPanelCreateTask *shop_item_detail_panel_create(ShopItemDetailPanelCreateTask *parent) {
    ShopItemDetailPanelCreateTask *task;

    task = task_create_after_parent(parent, shop_item_detail_panel);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->field_2c = 0;
    task->payload24->mode = 0;
    task->payload28->field_04 = lbl_8034B8E4;
    task->payload28->field_0c = lbl_8034B8E4;
    task->payload28->field_08 = lbl_8034B990;
    task->payload28->field_10 = lbl_8034B990;
    task->payload28->field_54 = 0;
    task->payload28->field_52 = 0;
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_00 = lbl_8034B994;
    return task;
}

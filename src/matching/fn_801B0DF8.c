typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopOptionListPanelCreateTask ShopOptionListPanelCreateTask;

typedef struct ShopOptionListPanelCreatePayload24 {
    u8 mode;
} ShopOptionListPanelCreatePayload24;

typedef struct ShopOptionListPanelCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x04];
    u8 field_40;
    u8 pad_41[0x11];
    u16 field_52;
    u16 field_54;
} ShopOptionListPanelCreatePayload28;

typedef struct ShopOptionListPanelCreatePayload38 {
    u8 pad_00[0x08];
    u16 field_08;
    u16 field_0a;
} ShopOptionListPanelCreatePayload38;

struct ShopOptionListPanelCreateTask {
    u8 pad_00[0x24];
    ShopOptionListPanelCreatePayload24 *payload24;
    ShopOptionListPanelCreatePayload28 *payload28;
    void *field_2c;
    void *payload30;
    u8 pad_34[0x04];
    ShopOptionListPanelCreatePayload38 *payload38;
};

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8CC;
extern const f32 lbl_8034B8C4;
extern const f32 lbl_8034B978;

extern ShopOptionListPanelCreateTask *task_create_after_parent(
    ShopOptionListPanelCreateTask *parent,
    void (*callback)(ShopOptionListPanelCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_draw_option_list_panel(ShopOptionListPanelCreateTask *task);
extern void panel_record_reset_to_lower(ShopOptionListPanelCreatePayload28 *payload);

ShopOptionListPanelCreateTask *shop_option_list_panel_create(ShopOptionListPanelCreateTask *parent) {
    ShopOptionListPanelCreateTask *task;

    task = task_create_after_parent(parent, shop_draw_option_list_panel);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload30 = arena_allocate_counted_flagged_list0(1, 0x20);
    task->payload38 = arena_allocate_counted_flagged_list0(1, 0x18);
    task->field_2c = 0;
    task->payload38->field_08 = 3;
    task->payload38->field_0a = 0;
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_00 = lbl_8034B8CC;
    task->payload28->field_40 = 0;
    task->payload28->field_54 = 0;
    task->payload28->field_52 = 0;
    task->payload24->mode = 0;
    task->payload28->field_04 = lbl_8034B8C4;
    task->payload28->field_0c = lbl_8034B8C4;
    task->payload28->field_08 = lbl_8034B978;
    task->payload28->field_10 = lbl_8034B978;
    panel_record_reset_to_lower(task->payload28);
    task->payload38->field_0a = 1;

    return task;
}

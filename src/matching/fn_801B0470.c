typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopSelectionPanelCreatePayload24 {
    u8 field_00;
    u8 pad_01[0x05];
    u16 field_06;
    u8 pad_08[0x40];
    void (*field_48)(void);
} ShopSelectionPanelCreatePayload24;

typedef struct ShopSelectionPanelCreatePayload28 {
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
    u8 pad_41[0x0b];
    void *field_4c;
    u8 pad_50[0x02];
    u16 field_52;
    u16 field_54;
} ShopSelectionPanelCreatePayload28;

typedef struct ShopSelectionPanelCreateTask {
    u8 pad_00[0x24];
    ShopSelectionPanelCreatePayload24 *payload24;
    ShopSelectionPanelCreatePayload28 *payload28;
    s32 field_2c;
} ShopSelectionPanelCreateTask;

typedef struct ShopSelectionPanelCreateTable {
    u8 pad_00[0x18];
    void *field_18;
} ShopSelectionPanelCreateTable;

extern const f32 lbl_8034B8C4;
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B930;
extern const f32 lbl_8034B934;
extern ShopSelectionPanelCreateTable selection_panel_record;

extern ShopSelectionPanelCreateTask *task_create_after_parent(
    void *owner,
    void (*callback)(ShopSelectionPanelCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_draw_selection_panel(ShopSelectionPanelCreateTask *task);
extern void shop_draw_panel_caption(void);
extern void panel_record_reset_to_lower(ShopSelectionPanelCreatePayload28 *payload);

ShopSelectionPanelCreateTask *shop_selection_panel_create(void *owner) {
    ShopSelectionPanelCreateTask *task;

    task = task_create_after_parent(owner, shop_draw_selection_panel);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_54 = 4;
    task->payload24->field_06 = 6;
    task->field_2c = 0;
    task->payload24->field_48 = shop_draw_panel_caption;
    task->payload28->field_40 = 0;
    task->payload24->field_00 = 0;
    task->payload28->field_04 = lbl_8034B8C4;
    task->payload28->field_0c = lbl_8034B8C4;
    task->payload28->field_08 = lbl_8034B930;
    task->payload28->field_10 = lbl_8034B930;
    task->payload28->field_00 = lbl_8034B934;
    task->payload28->field_52 = 1;
    task->payload28->field_4c = selection_panel_record.field_18;
    panel_record_reset_to_lower(task->payload28);

    return task;
}

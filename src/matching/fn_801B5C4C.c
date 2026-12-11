typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopCreateSelectionPanelPayload24 {
    u8 mode;
} ShopCreateSelectionPanelPayload24;

typedef struct ShopCreateSelectionPanelPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3c;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 field_47;
    u8 field_48;
    u8 field_49;
    u8 field_4a;
    u8 field_4b;
    u8 field_4c;
    u8 field_4d;
    u8 field_4e;
    u8 field_4f;
    u8 field_50;
    u8 field_51;
    u8 field_52;
    u8 field_53;
    u16 field_54;
    u16 field_56;
} ShopCreateSelectionPanelPayload28;

typedef struct ShopCreateSelectionPanelPayload30 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u16 field_18;
    u16 field_1a;
    u16 field_1c;
    u8 field_1e;
    u8 field_1f;
} ShopCreateSelectionPanelPayload30;

typedef struct ShopCreateSelectionPanelPayload38 {
    f32 field_00;
    f32 field_04;
    u16 field_08;
    u16 field_0a;
    u16 field_0c;
    u16 field_0e;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
} ShopCreateSelectionPanelPayload38;

typedef struct ShopCreateSelectionPanelTask {
    void *callback_00;
    struct ShopCreateSelectionPanelTask *next_04;
    struct ShopCreateSelectionPanelTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 field_1a;
    u8 child_count_1b;
    u32 field_1c;
    f32 value_20;
    ShopCreateSelectionPanelPayload24 *payload24;
    ShopCreateSelectionPanelPayload28 *payload28;
    void *field_2c;
    ShopCreateSelectionPanelPayload30 *payload30;
    void *field_34;
    ShopCreateSelectionPanelPayload38 *payload38;
} ShopCreateSelectionPanelTask;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8E4;
extern const f32 lbl_8034B8E8;
extern const f32 lbl_8034B8EC;

extern ShopCreateSelectionPanelTask *task_create_after_parent(
    ShopCreateSelectionPanelTask *parent,
    void (*callback)(ShopCreateSelectionPanelTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_paged_item_list_task(ShopCreateSelectionPanelTask *task);
extern void panel_record_reset_to_lower(ShopCreateSelectionPanelPayload28 *payload);

ShopCreateSelectionPanelTask *shop_create_selection_panel(ShopCreateSelectionPanelTask *parent) {
    ShopCreateSelectionPanelTask *task;

    task = task_create_after_parent(parent, shop_paged_item_list_task);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload30 = arena_allocate_counted_flagged_list0(1, 0x20);
    task->payload38 = arena_allocate_counted_flagged_list0(1, 0x18);
    task->field_2c = 0;
    task->payload38->field_08 = 0;
    task->payload38->field_0a = 0;
    task->payload30->field_1e = 0;
    task->payload30->field_1f = 3;
    task->payload28->field_40 = 0;
    task->payload24->mode = 0;
    task->payload28->field_04 = lbl_8034B8E4;
    task->payload28->field_0c = lbl_8034B8E4;
    task->payload28->field_08 = lbl_8034B8E8;
    task->payload28->field_10 = lbl_8034B8E8;
    task->payload28->field_1c = lbl_8034B8A4;
    task->payload28->field_20 = lbl_8034B8A4;
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_00 = lbl_8034B8EC;
    panel_record_reset_to_lower(task->payload28);

    return task;
}

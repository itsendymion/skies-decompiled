typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct DiscoveryDetailCreateWindowTaskPayload24 {
    u8 mode;
} DiscoveryDetailCreateWindowTaskPayload24;

typedef struct DiscoveryDetailCreateWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x08];
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    u8 pad_30[0x04];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x04];
    u8 field_40;
    u8 pad_41[0x0b];
    void *field_4c;
} DiscoveryDetailCreateWindowTaskPayload28;

typedef struct DiscoveryDetailCreateWindowTaskTask {
    u8 pad_00[0x24];
    DiscoveryDetailCreateWindowTaskPayload24 *payload_24;
    DiscoveryDetailCreateWindowTaskPayload28 *payload_28;
    u32 field_2c;
} DiscoveryDetailCreateWindowTaskTask;

typedef struct DiscoveryDetailCreateWindowTaskState {
    u8 pad_00[0x06];
    u16 value_06;
} DiscoveryDetailCreateWindowTaskState;

typedef struct DiscoveryDetailCreateWindowTaskEntry {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 pad_0c[0x1c];
} DiscoveryDetailCreateWindowTaskEntry;

typedef struct DiscoveryDetailCreateWindowTaskRoot {
    u8 pad_00[0x24];
    DiscoveryDetailCreateWindowTaskState *state_24;
} DiscoveryDetailCreateWindowTaskRoot;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8C4;
extern const f32 lbl_8034B8C8;
extern const f32 lbl_8034B8CC;
extern DiscoveryDetailCreateWindowTaskRoot *shop_screen_task;
extern DiscoveryDetailCreateWindowTaskEntry discovery_entries[];

extern void discovery_detail_window_task(DiscoveryDetailCreateWindowTaskTask *task);
extern DiscoveryDetailCreateWindowTaskTask *task_create_after_parent(
    void *owner,
    void (*callback)(DiscoveryDetailCreateWindowTaskTask *task)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern s32 discovery_rank_for_level(s16 value);
extern void panel_record_reset_to_lower(DiscoveryDetailCreateWindowTaskPayload28 *payload);
extern void panel_record_update_corners(DiscoveryDetailCreateWindowTaskPayload28 *payload);

DiscoveryDetailCreateWindowTaskTask *discovery_detail_create_window_task(void *owner) {
    DiscoveryDetailCreateWindowTaskTask *task = task_create_after_parent(owner, discovery_detail_window_task);
    s8 category;

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);

    category = (s8)discovery_rank_for_level(
        (s16)shop_screen_task->state_24->value_06
    );
    switch (category) {
    case 0:
        task->payload_28->field_4c =
            discovery_entries[shop_screen_task->state_24->value_06].field_00;
        break;
    case 1:
        task->payload_28->field_4c =
            discovery_entries[shop_screen_task->state_24->value_06].field_08;
        break;
    case 2:
        task->payload_28->field_4c =
            discovery_entries[shop_screen_task->state_24->value_06].field_04;
        break;
    default:
        task->payload_28->field_4c = 0;
        break;
    }

    task->payload_28->field_40 = 0;
    task->payload_24->mode = 0;
    task->payload_28->field_04 = lbl_8034B8C4;
    task->payload_28->field_0c = lbl_8034B8C4;
    task->payload_28->field_08 = lbl_8034B8C8;
    task->payload_28->field_10 = lbl_8034B8C8;
    task->payload_28->field_1c = lbl_8034B8A4;
    task->payload_28->field_20 = lbl_8034B8A4;
    task->payload_28->field_38 = lbl_8034B878;
    task->payload_28->field_34 = lbl_8034B878;
    task->payload_28->field_00 = lbl_8034B8CC;
    task->field_2c = 0;
    panel_record_reset_to_lower(task->payload_28);
    panel_record_update_corners(task->payload_28);

    return task;
}

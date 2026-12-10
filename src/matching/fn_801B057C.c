typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B057CPayload24 {
    u8 field_00;
    u8 pad_01[0x05];
    s16 field_06;
    u8 pad_08[0x40];
    void (*draw_48)(void *);
} Fn801B057CPayload24;

typedef struct Fn801B057CPayload28 {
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
    void *name_4c;
    u8 pad_50[0x02];
    u16 field_52;
    u16 kind_54;
    u16 member_56;
} Fn801B057CPayload28;

typedef struct Fn801B057CTask {
    u8 pad_00[0x24];
    Fn801B057CPayload24 *payload24;
    Fn801B057CPayload28 *payload28;
} Fn801B057CTask;

typedef struct Fn801B057CMember {
    void *name_00;
    s8 portrait_04;
    s8 level_05;
    s8 hp_06;
    s8 mp_07;
    u8 pad_08[8];
    s16 hp_max_10;
    s16 mp_max_12;
    u8 pad_14[0x10];
} Fn801B057CMember;

typedef struct Fn801B057CRootData {
    u8 pad_00[0x38];
    Fn801B057CMember members_38[1];
} Fn801B057CRootData;

typedef struct Fn801B057CRoot {
    u8 pad_00[0x24];
    Fn801B057CRootData *field_24;
} Fn801B057CRoot;

typedef struct Fn801B057CPlacement {
    f32 x;
    f32 y;
} Fn801B057CPlacement;

extern Fn801B057CRoot *shop_screen_task;
extern const Fn801B057CPlacement lbl_802B8F20[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8C4;

extern Fn801B057CTask *task_create_after_parent(void *owner, void (*callback)(Fn801B057CTask *));
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_draw_selection_panel(Fn801B057CTask *task);
extern void shop_draw_member_level_hp_mp(void *task);
extern void panel_record_reset_to_lower(Fn801B057CPayload28 *payload);

Fn801B057CTask *shop_create_member_status_panel(void *owner, u16 kind, u16 member) {
    Fn801B057CTask *task;

    task = task_create_after_parent(owner, shop_draw_selection_panel);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->member_56 = member;
    task->payload28->kind_54 = kind;
    task->payload24->field_06 = shop_screen_task->field_24->members_38[member].portrait_04;
    task->payload24->draw_48 = shop_draw_member_level_hp_mp;
    task->payload28->field_40 = 0;
    task->payload24->field_00 = 0;
    task->payload28->field_04 = lbl_8034B8C4;
    task->payload28->field_0c = lbl_8034B8C4;
    task->payload28->field_08 = lbl_802B8F20[kind].x;
    task->payload28->field_10 = lbl_802B8F20[kind].x;
    task->payload28->field_00 = lbl_802B8F20[kind].y;
    task->payload28->field_52 = 1;
    task->payload28->name_4c = shop_screen_task->field_24->members_38[member].name_00;
    panel_record_reset_to_lower(task->payload28);
    return task;
}

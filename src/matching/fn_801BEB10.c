typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ShopScreenCreateTaskPayload24 {
    u8 pad_00[0x128];
    u32 field_128;
    u8 pad_12c[0xcc];
    u32 values[0x13];
} ShopScreenCreateTaskPayload24;

typedef struct ShopScreenCreateTaskPayload2C {
    u32 field_00;
    u16 field_04;
    u16 field_06;
} ShopScreenCreateTaskPayload2C;

typedef struct ShopScreenCreateTaskObject {
    u8 pad_00[0x24];
    ShopScreenCreateTaskPayload24 *payload_24;
    void *payload_28;
    ShopScreenCreateTaskPayload2C *payload_2c;
    void *payload_30;
} ShopScreenCreateTaskObject;

extern s32 shop_screen_open;
extern u16 lbl_803473BC;
extern u8 lbl_803473BF;
extern ShopScreenCreateTaskObject *shop_screen_task;

extern ShopScreenCreateTaskObject *task_create_after_parent(
    void *owner,
    void (*callback)(ShopScreenCreateTaskObject *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_screen_task_step(ShopScreenCreateTaskObject *object);

ShopScreenCreateTaskObject *shop_screen_create_task(void *owner, s32 first, s32 value, s32 third) {
    u32 i;

    shop_screen_open = 1;
    shop_screen_task = task_create_after_parent(owner, shop_screen_task_step);
    shop_screen_task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x2c0);
    shop_screen_task->payload_2c = arena_allocate_counted_flagged_list0(1, 0x224);
    shop_screen_task->payload_30 = arena_allocate_counted_flagged_list0(1, 0x6cc);
    shop_screen_task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x5b8);

    shop_screen_task->payload_2c->field_00 = 0;
    shop_screen_task->payload_2c->field_04 = 0;
    shop_screen_task->payload_2c->field_06 = 0;
    for (i = 0; i < 19; i++) {
        shop_screen_task->payload_24->values[i] = 0;
    }

    shop_screen_task->payload_24->field_128 = (u8)third;
    lbl_803473BF = (u8)first;
    lbl_803473BC = (u16)value;
    return shop_screen_task;
}

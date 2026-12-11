typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CardMenuOpenToSavePayload CardMenuOpenToSavePayload;
typedef struct CardMenuOpenToSaveTask CardMenuOpenToSaveTask;

struct CardMenuOpenToSavePayload {
    u8 field_00;
    u8 field_01;
    u8 unknown_02[0x0E];
    u16 field_10;
    u8 unknown_12[6];
    f32 field_18;
    u8 unknown_1C[0x1F0];
    void *slot_20C[16];
};

struct CardMenuOpenToSaveTask {
    u8 unknown_00[0x19];
    u8 state_19;
    u8 unknown_1A[6];
    f32 value_20;
    CardMenuOpenToSavePayload *payload_24;
};

extern u32 card_menu_result;
extern const f32 lbl_8034B658;

extern void card_menu_task(CardMenuOpenToSaveTask *task);
extern CardMenuOpenToSaveTask *task_create_after_parent(
    CardMenuOpenToSaveTask *parent,
    void (*callback)(CardMenuOpenToSaveTask *task)
);
extern CardMenuOpenToSavePayload *arena_allocate_counted_flagged_list0(s32 count, s32 size);

CardMenuOpenToSaveTask *card_menu_open_to_save(CardMenuOpenToSaveTask *parent, u16 value_10) {
    CardMenuOpenToSaveTask *task;

    card_menu_result = 0;
    task = task_create_after_parent(parent, card_menu_task);
    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x270);
    task->payload_24->field_01 = 0;
    task->payload_24->field_18 = lbl_8034B658;
    task->payload_24->field_10 = value_10;
    task->payload_24->slot_20C[0] = 0;
    task->payload_24->slot_20C[1] = 0;
    task->payload_24->slot_20C[2] = 0;
    task->payload_24->slot_20C[3] = 0;
    task->payload_24->slot_20C[4] = 0;
    task->payload_24->slot_20C[5] = 0;
    task->payload_24->slot_20C[6] = 0;
    task->payload_24->slot_20C[7] = 0;
    task->payload_24->slot_20C[8] = 0;
    task->payload_24->slot_20C[9] = 0;
    task->payload_24->slot_20C[10] = 0;
    task->payload_24->slot_20C[11] = 0;
    task->payload_24->slot_20C[12] = 0;
    task->payload_24->slot_20C[13] = 0;
    task->payload_24->slot_20C[14] = 0;
    task->payload_24->slot_20C[15] = 0;
    task->payload_24->field_00 = 0;
    return task;
}

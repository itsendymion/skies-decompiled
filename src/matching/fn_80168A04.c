typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef double f64;

extern f64 __fabs(f64 value);

inline f64 fabs(f64 value)
{
    return __fabs(value);
}

typedef struct SfxTaskGiveSlotTask SfxTaskGiveSlotTask;
typedef struct SfxTaskGiveSlotPayload SfxTaskGiveSlotPayload;

struct SfxTaskGiveSlotTask {
    void *callback_00;
    SfxTaskGiveSlotTask *next_04;
    SfxTaskGiveSlotTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 field_1a;
    u8 child_count_1b;
    u8 field_1c;
    u8 field_1d;
    u8 field_1e;
    u8 field_1f;
    float value_20;
    SfxTaskGiveSlotPayload *payload_24;
};

struct SfxTaskGiveSlotPayload {
    u32 value_00;
    u32 sequence_04;
    s32 value_08;
    u8 value_0c;
    u8 value_0d;
    s8 field_0e;
    s8 current_0f;
    u16 value_10;
    u16 field_12;
    u32 field_14;
    u32 packed_18;
    float value_1c;
    float value_20;
    float value_24;
    float value_28;
    SfxTaskGiveSlotTask *field_2c;
    SfxTaskGiveSlotTask *previous_30;
    SfxTaskGiveSlotTask *next_34;
};

typedef struct SfxTaskGiveSlotEntry {
    SfxTaskGiveSlotTask *task;
    s32 state;
} SfxTaskGiveSlotEntry;

extern SfxTaskGiveSlotEntry sfx_slot_table[3];

extern s32 sound_handle_is_playing(u32 value);
extern void sound_request_stop_by_id(u32 value);

s32 sfx_task_give_slot(SfxTaskGiveSlotTask *task, s32 state)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (sfx_slot_table[i].task == 0) {
            sfx_slot_table[i].task = task;
            sfx_slot_table[i].state = state;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (sfx_slot_table[i].task->payload_24->current_0f < task->payload_24->current_0f) {
            if (sfx_slot_table[i].state == 2 || sfx_slot_table[i].state == 3) {
                if (sound_handle_is_playing(sfx_slot_table[i].task->payload_24->value_00) != 0) {
                    sound_request_stop_by_id(sfx_slot_table[i].task->payload_24->value_00);
                }
                sfx_slot_table[i].task->state_19 = 5;
                sfx_slot_table[i].task->payload_24->value_00 = 0;
            }
            sfx_slot_table[i].task = task;
            sfx_slot_table[i].state = state;
            return 1;
        }
    }
    if (task->payload_24->value_00 > 2 && state != 1) {
        if (sound_handle_is_playing(task->payload_24->value_00) != 0) {
            sound_request_stop_by_id(task->payload_24->value_00);
        }
    }
    task->state_19 = 5;
    return 0;
}

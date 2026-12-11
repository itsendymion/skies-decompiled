typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

extern f64 __fabs(f64 value);

inline f64 fabs(f64 value)
{
    return __fabs(value);
}

typedef struct PannedSfxTaskRunTask PannedSfxTaskRunTask;
typedef struct PannedSfxTaskRunPayload PannedSfxTaskRunPayload;

struct PannedSfxTaskRunTask {
    void (*callback_00)(PannedSfxTaskRunTask *);
    PannedSfxTaskRunTask *next_04;
    PannedSfxTaskRunTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1a;
    u8 child_count_1b;
    u32 field_1c;
    f32 value_20;
    PannedSfxTaskRunPayload *payload_24;
};

struct PannedSfxTaskRunPayload {
    u32 value_00;
    u32 sequence_04;
    s32 value_08;
    s8 value_0c;
    s8 value_0d;
    s8 value_0e;
    s8 result_0f;
    u16 value_10;
    u16 value_12;
    u32 field_14;
    u32 packed_18;
    f32 value_1c;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    u32 field_2c;
    PannedSfxTaskRunTask *previous_30;
    PannedSfxTaskRunTask *next_34;
};

typedef struct PannedSfxTaskRunManagerEntry {
    PannedSfxTaskRunTask *task;
    u32 state;
} PannedSfxTaskRunManagerEntry;

typedef struct PannedSfxTaskRunManager {
    PannedSfxTaskRunManagerEntry entries[3];
} PannedSfxTaskRunManager;

extern s32 sfx_sequence_serial;
extern PannedSfxTaskRunTask *sound_emitter_list;
extern PannedSfxTaskRunManager sfx_slot_table;
extern u32 field_script_state[];
extern const f64 lbl_8034AB18;
extern const f64 lbl_8034AB50;

extern s8 sfx_listener_volume_pan(PannedSfxTaskRunPayload *payload);
extern void sfx_task_give_slot(PannedSfxTaskRunTask *task, s32 state);
extern void bound_sfx_slots_service(void);
extern s32 sound_handle_is_playing(u32 value);
extern void sound_request_stop_by_id(u32 value);

void panned_sfx_task_run(PannedSfxTaskRunTask *task)
{
    PannedSfxTaskRunPayload *payload;
    PannedSfxTaskRunTask *previous;
    PannedSfxTaskRunTask *next;
    s8 result;
    s32 index;
    u8 table_index;
    s32 last;

    last = 0;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xff;
    }

    payload = task->payload_24;
    if (payload->previous_30 == 0) {
        sfx_slot_table.entries[0].task = 0;
        sfx_slot_table.entries[0].state = 0;
        sfx_slot_table.entries[1].task = 0;
        sfx_slot_table.entries[1].state = 0;
        sfx_slot_table.entries[2].task = 0;
        sfx_slot_table.entries[2].state = 0;
    }
    if (payload->next_34 == 0) {
        last = 1;
    }

    switch (task->state_19) {
    case 0:
    case 0xfe:
        sfx_sequence_serial += 1;
        if (sfx_sequence_serial == 0) {
            sfx_sequence_serial = 1;
        }
        payload->sequence_04 = sfx_sequence_serial;
        table_index = payload->packed_18 >> 8;
        if (table_index != 0) {
            field_script_state[0x586 + table_index] = payload->sequence_04;
        }
        task->state_19 = 5;

    case 5:
        result = sfx_listener_volume_pan(payload);
        if (result > -0x7f && result != payload->result_0f) {
            payload->result_0f = result;
            sfx_task_give_slot(task, 1);
        }
        break;

    case 10:
        if (sound_handle_is_playing(payload->value_00) == 0) {
            payload->value_00 = 0;
            task->state_19 = 5;
            break;
        }
        result = sfx_listener_volume_pan(payload);
        if (result == -0x7f) {
            sound_request_stop_by_id(payload->value_00);
            payload->value_00 = 0;
            task->state_19 = 5;
            break;
        }
        if (fabs((f64)((s32)result - (s32)payload->result_0f)) >= lbl_8034AB50) {
            payload->result_0f = result;
            sfx_task_give_slot(task, 2);
        } else {
            sfx_task_give_slot(task, 3);
        }
        break;

    case 0xff:
        if (payload->value_00 >= 2 && sound_handle_is_playing(payload->value_00) == 1) {
            sound_request_stop_by_id(payload->value_00);
        }
        for (index = 0; index < 3; index++) {
            if (sfx_slot_table.entries[index].task == task) {
                sfx_slot_table.entries[index].task = 0;
                sfx_slot_table.entries[index].state = 0;
                break;
            }
        }

        payload = task->payload_24;
        previous = payload->previous_30;
        if (previous == 0) {
            sound_emitter_list = payload->next_34;
        } else {
            previous->payload_24->next_34 = payload->next_34;
        }

        payload = task->payload_24;
        next = payload->next_34;
        if (next != 0) {
            next->payload_24->previous_30 = payload->previous_30;
        }
        task->flags_18 |= 0x40;
        break;
    }

    if (last != 0) {
        bound_sfx_slots_service();
        sfx_slot_table.entries[0].task = 0;
        sfx_slot_table.entries[0].state = 0;
        sfx_slot_table.entries[1].task = 0;
        sfx_slot_table.entries[1].state = 0;
        sfx_slot_table.entries[2].task = 0;
        sfx_slot_table.entries[2].state = 0;
    }
}

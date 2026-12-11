typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct PlainSfxTaskRunTask PlainSfxTaskRunTask;
typedef struct PlainSfxTaskRunPayload PlainSfxTaskRunPayload;

struct PlainSfxTaskRunTask {
    void (*callback_00)(PlainSfxTaskRunTask *task);
    PlainSfxTaskRunTask *next_04;
    PlainSfxTaskRunTask *parent_08;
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
    u32 field_20;
    PlainSfxTaskRunPayload *payload_24;
};

struct PlainSfxTaskRunPayload {
    u32 handle_00;
    u32 status_04;
    s32 value_08;
    u8 value_0c;
    u8 value_0d;
    u8 field_0e;
    u8 field_0f;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 value_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    PlainSfxTaskRunTask *field_2c;
    PlainSfxTaskRunTask *previous_30;
    PlainSfxTaskRunTask *next_34;
};

typedef struct PlainSfxTaskRunManager {
    u32 activeCount;
    u32 pendingCount;
    u32 firstSequence;
    u32 lastSequence;
    u32 currentGeneration;
    u32 nextGeneration;
} PlainSfxTaskRunManager;

extern PlainSfxTaskRunManager sfx_slot_table;
extern PlainSfxTaskRunTask *sound_emitter_list;

extern void bound_sfx_slots_service(void);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);
extern s32 sound_handle_is_playing(u32 handle);
extern void sound_request_stop_by_id(u32 handle);

void plain_sfx_task_run(PlainSfxTaskRunTask *task) {
    s32 clear_manager = 0;
    PlainSfxTaskRunPayload *payload;

    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    payload = task->payload_24;
    if (payload->previous_30 == 0) {
        sfx_slot_table.activeCount = 0;
        sfx_slot_table.pendingCount = 0;
        sfx_slot_table.firstSequence = 0;
        sfx_slot_table.lastSequence = 0;
        sfx_slot_table.currentGeneration = 0;
        sfx_slot_table.nextGeneration = 0;
    }
    if (payload->next_34 == 0) {
        clear_manager = 1;
    }

    switch (task->state_19) {
    case 0:
    case 0xFE:
        payload->handle_00 = sound_effect_play(-1, payload->value_0c, payload->value_0d);
        payload->status_04 = 0;
        task->state_19 = 10;
        break;
    case 10:
        if (sound_handle_is_playing(payload->handle_00) == 0) {
            task->state_19 = 0xFF;
        }
        break;
    case 0xFF:
        if (sound_handle_is_playing(payload->handle_00) == 1) {
            sound_request_stop_by_id(payload->handle_00);
        }
        if (task->payload_24->previous_30 == 0) {
            sound_emitter_list = task->payload_24->next_34;
        } else {
            task->payload_24->previous_30->payload_24->next_34 = task->payload_24->next_34;
        }
        if (task->payload_24->next_34 != 0) {
            task->payload_24->next_34->payload_24->previous_30 = task->payload_24->previous_30;
        }
        task->flags_18 |= 0x40;
        break;
    }

    if (clear_manager != 0) {
        bound_sfx_slots_service();
        sfx_slot_table.activeCount = 0;
        sfx_slot_table.pendingCount = 0;
        sfx_slot_table.firstSequence = 0;
        sfx_slot_table.lastSequence = 0;
        sfx_slot_table.currentGeneration = 0;
        sfx_slot_table.nextGeneration = 0;
    }
}

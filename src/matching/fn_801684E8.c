typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

typedef struct BoundSfxTaskRunTask BoundSfxTaskRunTask;
typedef struct BoundSfxTaskRunPayload BoundSfxTaskRunPayload;

struct BoundSfxTaskRunTask {
    void *callback_00;
    BoundSfxTaskRunTask *next_04;
    BoundSfxTaskRunTask *parent_08;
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
    f32 value_20;
    BoundSfxTaskRunPayload *payload_24;
};

struct BoundSfxTaskRunPayload {
    void *field_00;
    u32 sequence_04;
    s32 field_08;
    u8 arg_0c;
    u8 arg_0d;
    s8 field_0e;
    s8 current_0f;
    s16 field_10;
    u16 delay_12;
    u32 field_14;
    u32 field_18;
    f32 value_1c;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    BoundSfxTaskRunTask *field_2c;
    BoundSfxTaskRunTask *previous_30;
    BoundSfxTaskRunTask *next_34;
};

typedef struct BoundSfxTaskRunManager {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} BoundSfxTaskRunManager;

extern s32 sfx_sequence_serial;
extern BoundSfxTaskRunTask *sound_emitter_list;
extern u64 sound_emitter_pans;
extern BoundSfxTaskRunManager sfx_slot_table;
extern const f32 lbl_8034AB4C;
extern const f64 lbl_8034AB50;
extern const f32 lbl_8034AB5C;

extern s32 sfx_listener_volume_pan(BoundSfxTaskRunPayload *payload);
extern void *sound_effect_play(s32 first, u8 second, u8 third);
extern void sound_handle_set_volume(void *object, s32 value);
extern s32 sound_handle_is_playing(void *object);
extern void sound_request_stop_by_id(void *object);
extern s32 game_rand(void);
extern s32 ship_stats_table_update_stub(void *object);
extern void bound_sfx_slots_service(void);
extern f64 __fabs(f64 value);

void bound_sfx_task_run(BoundSfxTaskRunTask *task)
{
    BoundSfxTaskRunPayload *payload;
    s32 value;
    s32 end;

    end = 0;
    payload = task->payload_24;
    if ((task->flags_18 & 0x20) != 0 ||
        (payload->field_2c->flags_18 & 0x40) != 0) {
        task->state_19 = 0xff;
    }

    if (payload->previous_30 == 0) {
        sfx_slot_table.field_00 = 0;
        sfx_slot_table.field_04 = 0;
        sfx_slot_table.field_08 = 0;
        sfx_slot_table.field_0c = 0;
        sfx_slot_table.field_10 = 0;
        sfx_slot_table.field_14 = 0;
    }
    if (payload->next_34 == 0) {
        end = 1;
    }

    switch (task->state_19) {
    case 0xfe:
    case 0:
        sfx_sequence_serial++;
        if (sfx_sequence_serial == 0) {
            sfx_sequence_serial = 1;
        }
        payload->sequence_04 = sfx_sequence_serial;
        task->state_19 = 5;
        /* fall through */
    case 5:
        value = sfx_listener_volume_pan(payload);
        if ((s8)value > -0x7f && (s8)value != payload->current_0f) {
            payload->field_00 = sound_effect_play(0xf, payload->arg_0c, payload->arg_0d);
            sound_handle_set_volume(payload->field_00, value);
            payload->current_0f = value;
            payload->delay_12 = (s32)(lbl_8034AB4C *
                (lbl_8034AB5C * game_rand())) + 1;
            task->state_19 = 10;
        } else if (payload->field_10 != 0) {
            task->state_19 = 0xff;
        }
        break;
    case 10:
        if (sound_handle_is_playing(payload->field_00) == 0) {
            task->state_19 = 0xff;
            break;
        }
        value = sfx_listener_volume_pan(payload);
        if (__fabs((f64)((s8)value - payload->current_0f)) >= lbl_8034AB50) {
            sound_handle_set_volume(payload->field_00, value);
            payload->current_0f = value;
        }
        if (payload->field_0e != -1) {
            ship_stats_table_update_stub(&sound_emitter_pans);
        }
        if ((s8)value == -0x7f) {
            sound_request_stop_by_id(payload->field_00);
            payload->field_00 = 0;
            task->state_19 = 5;
        }
        break;
    case 0xff:
        if ((u32)payload->field_00 >= 2) {
            if (sound_handle_is_playing(payload->field_00) == 1) {
                sound_request_stop_by_id(payload->field_00);
            }
        }
        if (task->payload_24->previous_30 == 0) {
            sound_emitter_list = task->payload_24->next_34;
        } else {
            task->payload_24->previous_30->payload_24->next_34 =
                task->payload_24->next_34;
        }
        if (task->payload_24->next_34 != 0) {
            task->payload_24->next_34->payload_24->previous_30 =
                task->payload_24->previous_30;
        }
        task->flags_18 |= 0x40;
        break;
    default:
        break;
    }

    if (end != 0) {
        bound_sfx_slots_service();
    }
}

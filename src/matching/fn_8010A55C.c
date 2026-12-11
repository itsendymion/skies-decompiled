typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct Modifi2HandlerTaskRouteTask Modifi2HandlerTaskRouteTask;
typedef struct Modifi2HandlerTaskRouteRecord Modifi2HandlerTaskRouteRecord;
typedef struct Modifi2HandlerTaskRouteTime Modifi2HandlerTaskRouteTime;

struct Modifi2HandlerTaskRouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Modifi2HandlerTaskRouteRecord* record_24;
};

struct Modifi2HandlerTaskRouteTime {
    u8 pad_00[0x04];
    u32 frames_04;
};

struct Modifi2HandlerTaskRouteRecord {
    u8 pad_000[0x0E8];
    Modifi2HandlerTaskRouteTime* time_E8;
    u8 pad_0EC[0x084];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x018];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[0x004];
    u32 word_198;
};

extern f32 lbl_80349C30;
extern f32 lbl_80349C34;

extern s32 modifi_callback13(Modifi2HandlerTaskRouteTask* task, Modifi2HandlerTaskRouteRecord* src);
extern void actor_script_state_create(Modifi2HandlerTaskRouteTask* task);
extern void script_handler_install(Modifi2HandlerTaskRouteRecord* record, s32 id, void* callback);
extern void ship_route_select_pointer(Modifi2HandlerTaskRouteRecord* record, s32 id);
extern s32 script_actor_step(Modifi2HandlerTaskRouteRecord* record);
extern s32 fade_layer_object_shown(Modifi2HandlerTaskRouteRecord* record);
extern void actor_apply_animation_offset(Modifi2HandlerTaskRouteRecord* record);
extern void actor_script_state_free(Modifi2HandlerTaskRouteRecord* record);
extern void route_task_release(Modifi2HandlerTaskRouteTask* task);

/*
 * "modifi2" handler (lbl_802E2888): script-driven route object that advances its
 * motion frame each tick and sets +0x198 when the motion wraps.
 */
void modifi2_handler_task(Modifi2HandlerTaskRouteTask* task) {
    Modifi2HandlerTaskRouteRecord* record;
    Modifi2HandlerTaskRouteRecord* initRecord;
    s32 state;
    f32 zero;

    state = task->state_19;
    record = task->record_24;

    switch (state) {
    case 0:
    case 0xFE:
        actor_script_state_create(task);
        /* Callback 13 copies motion state from a source record. */
        script_handler_install(record, 0x0D, modifi_callback13);
        ship_route_select_pointer(record, 5);
        initRecord = task->record_24;
        zero = lbl_80349C30;
        initRecord->half_172 = 0;
        initRecord->half_170 = 0;
        initRecord->value_190 = zero;
        initRecord->value_18C = zero;
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (script_actor_step(record) != 0) {
            break;
        }
        if (fade_layer_object_shown(record) == 1) {
            actor_apply_animation_offset(record);
        }
        if (record->time_E8 != 0) {
            zero = lbl_80349C30;
            record->value_18C += record->value_190;
            /* Negative rate: wrap forward by the frame count. */
            if (zero > record->value_190) {
                if (!(zero > record->value_18C)) {
                    break;
                }
                record->word_198 = 1;
                do {
                    record->value_18C = (f32)record->time_E8->frames_04 + record->value_18C;
                } while (record->value_18C < zero);
            } else {
                /* Positive rate: end reached past the last frame (frames - 1.0). */
                if (!(record->value_18C > (f32)record->time_E8->frames_04 - lbl_80349C34)) {
                    break;
                }
                record->word_198 = 1;
                if (record->value_18C >= (f32)record->time_E8->frames_04) {
                    record->value_18C = zero;
                }
            }
        } else {
            record->word_198 = 1;
        }
        break;
    case 2:
    case 0xFF:
        /* Route state teardown, then task teardown. */
        actor_script_state_free(record);
        route_task_release(task);
        break;
    }
}

typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ModifiHandlerTaskRouteTask ModifiHandlerTaskRouteTask;
typedef struct ModifiHandlerTaskRouteRecord ModifiHandlerTaskRouteRecord;

struct ModifiHandlerTaskRouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    ModifiHandlerTaskRouteRecord* record_24;
};

struct ModifiHandlerTaskRouteRecord {
    u8 pad_000[0x170];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x018];
    f32 value_18C;
    f32 value_190;
};

extern f32 lbl_80349C30;

extern s32 modifi_callback13(ModifiHandlerTaskRouteTask* task, ModifiHandlerTaskRouteRecord* src);
extern void actor_script_state_create(ModifiHandlerTaskRouteTask* task);
extern void script_handler_install(ModifiHandlerTaskRouteRecord* record, s32 id, void* callback);
extern void ship_route_select_pointer(ModifiHandlerTaskRouteRecord* record, s32 id);
extern s32 script_actor_step(ModifiHandlerTaskRouteRecord* record);
extern s32 fade_layer_object_shown(ModifiHandlerTaskRouteRecord* record);
extern void actor_apply_animation_offset(ModifiHandlerTaskRouteRecord* record);
extern void actor_script_state_free(ModifiHandlerTaskRouteRecord* record);
extern void route_task_release(ModifiHandlerTaskRouteTask* task);

/*
 * "modifi" handler (lbl_802E2888): the "modifi2" setup and step without the
 * motion frame advance.
 */
void modifi_handler_task(ModifiHandlerTaskRouteTask* task) {
    ModifiHandlerTaskRouteRecord* record;
    ModifiHandlerTaskRouteRecord* initRecord;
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
        break;
    case 2:
    case 0xFF:
        actor_script_state_free(record);
        route_task_release(task);
        break;
    }
}

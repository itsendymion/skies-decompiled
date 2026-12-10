typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTask8010A740 RouteTask8010A740;
typedef struct RouteRecord8010A740 RouteRecord8010A740;

struct RouteTask8010A740 {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    RouteRecord8010A740* record_24;
};

struct RouteRecord8010A740 {
    u8 pad_000[0x170];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x018];
    f32 value_18C;
    f32 value_190;
};

extern f32 lbl_80349C30;

extern s32 modifi_callback13(RouteTask8010A740* task, RouteRecord8010A740* src);
extern void actor_script_state_create(RouteTask8010A740* task);
extern void script_handler_install(RouteRecord8010A740* record, s32 id, void* callback);
extern void ship_route_select_pointer(RouteRecord8010A740* record, s32 id);
extern s32 script_actor_step(RouteRecord8010A740* record);
extern s32 fade_layer_object_shown(RouteRecord8010A740* record);
extern void actor_apply_animation_offset(RouteRecord8010A740* record);
extern void actor_script_state_free(RouteRecord8010A740* record);
extern void route_task_release(RouteTask8010A740* task);

/*
 * "modifi" handler (lbl_802E2888): the "modifi2" setup and step without the
 * motion frame advance.
 */
void modifi_handler_task(RouteTask8010A740* task) {
    RouteRecord8010A740* record;
    RouteRecord8010A740* initRecord;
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

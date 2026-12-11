typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct AttachedModelRouteTaskModelInner {
    u8 pad_00[0x08];
    void *value_08;
} AttachedModelRouteTaskModelInner;

typedef struct AttachedModelRouteTaskModel {
    AttachedModelRouteTaskModelInner *inner_00;
    void *value_04;
} AttachedModelRouteTaskModel;

typedef struct AttachedModelRouteTaskPair {
    u8 pad_00[0x24];
    Vec3f *position_24;
    Vec3f *rotation_28;
} AttachedModelRouteTaskPair;

typedef struct AttachedModelRouteTaskRecord {
    u8 pad_00[0x38];
    Vec3f position_38;
    Vec3f rotation_44;
    u8 pad_50[0x64];
    Vec3f vector_b4;
    Vec3f vector_c0;
    u8 pad_cc[0x34];
    AttachedModelRouteTaskModel *model_100;
    u8 pad_104[0x6C];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x18];
    float value_18C;
    float value_190;
    u8 pad_194[0x28];
    AttachedModelRouteTaskPair *pair_1BC;
    u8 pad_1C0[0x4C];
    Vec3f vector_20C;
    u8 pad_218[0x34];
    Vec3f vector_24C;
} AttachedModelRouteTaskRecord;

typedef struct AttachedModelRouteTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    AttachedModelRouteTaskRecord *record_24;
} AttachedModelRouteTaskTask;

extern s32 attached_model_copy_route_state(AttachedModelRouteTaskRecord *object, AttachedModelRouteTaskRecord *source);
extern void attached_model_place(AttachedModelRouteTaskRecord *record);
extern void route_task_release(AttachedModelRouteTaskTask *task);
extern void actor_script_state_create(AttachedModelRouteTaskTask *task);
extern void script_handler_install(AttachedModelRouteTaskRecord *record, s32 id, void *callback);
extern s32 script_actor_step(AttachedModelRouteTaskRecord *record);
extern void actor_script_state_free(AttachedModelRouteTaskRecord *record);
extern s32 fade_layer_object_shown(AttachedModelRouteTaskRecord *record);
extern void route_object_draw_animated_model(AttachedModelRouteTaskRecord *record, s32 value, void *resource);
extern void texture_cache_release_list(AttachedModelRouteTaskModel *model, s32 value);
extern void texture_cache_register_list(void *model);
extern float lbl_80349C78;

void attached_model_route_task(AttachedModelRouteTaskTask *task) {
    AttachedModelRouteTaskRecord *initRecord;
    AttachedModelRouteTaskRecord *record;
    AttachedModelRouteTaskModel *model;
    float zero;
    float x;
    float y;
    float z;
    u8 state;

    state = task->state_19;
        record = task->record_24;

    switch (state) {
    case 0:
    case 0xFE:
        actor_script_state_create(task);
        script_handler_install(record, 0x0D, attached_model_copy_route_state);
        initRecord = task->record_24;
        initRecord->half_172 = 0;
        initRecord->half_170 = 0;
        texture_cache_register_list(initRecord->model_100);
        zero = lbl_80349C78;
        initRecord->value_190 = zero;
        initRecord->value_18C = zero;
        if (record->pair_1BC != 0) {
            record->pair_1BC->position_24 = &record->vector_b4;
            record->pair_1BC->rotation_28 = &record->vector_c0;
        }
        x = record->position_38.x;
        y = record->position_38.y;
        z = record->position_38.z;
        record->vector_24C.z = z;
        record->vector_24C.y = y;
        record->vector_24C.x = x;
        x = record->rotation_44.x;
        y = record->rotation_44.y;
        z = record->rotation_44.z;
        record->vector_20C.z = z;
        record->vector_20C.y = y;
        record->vector_20C.x = x;
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (script_actor_step(record) != 0) {
            break;
        }
        if (fade_layer_object_shown(record) == 1) {
            model = record->model_100;
            if (model != 0) {
                route_object_draw_animated_model(record, 0, model->value_04);
            } else {
                route_object_draw_animated_model(record, 0, 0);
            }
        }
        if (record->pair_1BC != 0) {
            attached_model_place(record);
        }
        break;
    case 2:
    case 0xFF:
        actor_script_state_free(record);
        model = record->model_100;
        if (model != 0 && model->inner_00->value_08 != 0) {
            texture_cache_release_list(model, 0);
        }
        route_task_release(task);
        break;
    }
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct LightEffectTaskTask LightEffectTaskTask;
typedef struct LightEffectTaskObject LightEffectTaskObject;
typedef struct LightEffectTaskValue LightEffectTaskValue;
typedef struct LightEffectTaskEntry LightEffectTaskEntry;

struct LightEffectTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    LightEffectTaskObject *object_24;
};

struct LightEffectTaskValue {
    u16 kind_00;
    u8 pad_02[2];
    f32 field_04;
    u8 pad_08[0x1C];
    f32 field_24;
    f32 field_28;
};

struct LightEffectTaskEntry {
    u8 pad_00[4];
    f32 field_04;
    u32 field_08;
    f32 field_0C;
};

struct LightEffectTaskObject {
    u8 pad_000[0xE4];
    void *field_E4;
    u8 pad_0E8[0xA0];
    u32 flags_188;
    u8 pad_18C[0x70];
    s16 mode_1FC;
    s16 index_1FE;
    s16 index_200;
    s16 init_index_202;
    s16 init_index_204;
    u8 pad_206[6];
    s32 duration_20C;
    s32 duration_210;
    u8 pad_214[0x38];
    f32 value_24C;
    f32 value_250;
    f32 value_254;
    f32 value_258;
    LightEffectTaskValue *value_25C;
    LightEffectTaskEntry *entry_260;
    LightEffectTaskEntry *entry_264;
};

extern char light_effect_commands[];
extern int object_textures_register(LightEffectTaskObject *object);
extern int object_commands_dispatch(LightEffectTaskTask *task, void *resource, int mode);
extern void light_effect_record_create(LightEffectTaskObject *object);
extern int actor_poll_sync_record(LightEffectTaskObject *object);
extern int fade_layer_object_shown(LightEffectTaskObject *object);
extern void vertex_set_advance_wave(LightEffectTaskValue *value);
extern int effect_value_track_step(LightEffectTaskObject *object);
extern int effect_value_track_step_twin(LightEffectTaskObject *object);
extern void texcoord_translate_tree(void *object, int first, int second, int mode);
extern void fn_8024DA8C(void);
extern void route_object_draw_plain_wrapped(LightEffectTaskObject *object);
extern void vertex_set_free(LightEffectTaskValue *value);
extern void route_task_release_models(LightEffectTaskTask *task);

#define LOAD_ENTRY(object, entry_field, resource_field, index_field, duration_field, value_field, flag) \
    do { \
        entry = (object)->entry_field; \
        if (entry != 0 && (object)->value_25C != 0) { \
            (object)->flags_188 |= (flag); \
            (object)->value_25C->resource_field = entry->field_04; \
            (object)->entry_field = entry; \
            (object)->index_field = 0; \
            (object)->duration_field = entry->field_08; \
            (object)->value_field = entry->field_0C; \
        } \
    } while (0)

#define UPDATE_VALUE(object) \
    if (((object)->flags_188 & 2) != 0) { \
        vertex_set_advance_wave((object)->value_25C); \
        if (((object)->flags_188 & 8) != 0) { \
            effect_value_track_step(object); \
        } \
        if (((object)->flags_188 & 4) != 0) { \
            effect_value_track_step_twin(object); \
        } \
    } \
    if (((object)->flags_188 & 1) != 0) { \
        texcoord_translate_tree((object)->field_E4, (object)->index_1FE, \
                    (object)->index_200, (object)->mode_1FC); \
    } \
    fn_8024DA8C(); \
    route_object_draw_plain_wrapped(object)

void light_effect_task(LightEffectTaskTask *task)
{
    LightEffectTaskObject *object = task->object_24;
    u32 result;
    u32 flags;
    u32 state_result;
    LightEffectTaskEntry *entry;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        object_textures_register(object);
        if (object_commands_dispatch(task, light_effect_commands, 5) == 0 && object->value_25C == 0) {
            light_effect_record_create(object);
        }
        result = actor_poll_sync_record(object);
        if ((object->flags_188 & 0x10000) != 0) {
            if (result == 1) {
                LOAD_ENTRY(object, entry_260, field_24, init_index_202,
                           duration_20C, value_24C, 8);
                LOAD_ENTRY(object, entry_264, field_28, init_index_204,
                           duration_210, value_250, 4);
            }
            task->state_19 = 2;
        } else {
            if (object->entry_260 != 0 || object->entry_264 != 0) {
                if (result == 1) {
                    task->state_19 = 1;
                } else {
                    task->state_19 = 3;
                }
            } else if (result == 2) {
                task->state_19 = 3;
            } else {
                task->state_19 = 2;
            }
        }
        break;

    case 1:
        LOAD_ENTRY(object, entry_260, field_24, init_index_202, duration_20C, value_24C, 8);
        LOAD_ENTRY(object, entry_264, field_28, init_index_204, duration_210, value_250, 4);
        task->state_19 = 2;
        /* fall through */

    case 2:
        state_result = actor_poll_sync_record(object);
        flags = object->flags_188;
        if ((flags & 0x10000) != 0) {
            if (state_result == 1) {
                LOAD_ENTRY(object, entry_260, field_24, init_index_202,
                           duration_20C, value_24C, 8);
                LOAD_ENTRY(object, entry_264, field_28, init_index_204,
                           duration_210, value_250, 4);
            } else if (state_result == 2) {
                if ((flags & 8) != 0) {
                    object->value_25C->field_24 = object->value_254;
                }
                flags = object->flags_188;
                if ((flags & 4) != 0) {
                    object->value_25C->field_28 = object->value_258;
                }
                flags = object->flags_188;
                object->flags_188 = flags & ~0xC;
            }
        } else if (state_result == 2) {
            task->state_19 = 3;
            break;
        }
        if (fade_layer_object_shown(object) != 0) {
            UPDATE_VALUE(object);
        }
        break;

    case 3:
        if (actor_poll_sync_record(object) == 1) {
            LOAD_ENTRY(object, entry_260, field_24, init_index_202,
                       duration_20C, value_24C, 8);
            LOAD_ENTRY(object, entry_264, field_28, init_index_204,
                       duration_210, value_250, 4);
            task->state_19 = 2;
            if (fade_layer_object_shown(object) != 0) {
                UPDATE_VALUE(object);
            }
        }
        break;

    default:
        if (object->value_25C != 0) {
            vertex_set_free(object->value_25C);
            object->value_25C = 0;
        }
        route_task_release_models(task);
        break;
    }
}

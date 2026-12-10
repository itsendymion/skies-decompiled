typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;
typedef struct Model {
    u8 pad[8];
    void *resource;
} Model;
typedef struct Clip {
    u32 unknown, length;
} Clip;
typedef struct Sequence {
    u8 pad[8];
    int resource;
    u32 unknown, flags;
    s16 start, end, unknown18, fade_duration, release;
    u8 pad1E[2];
    f32 rotation[3], frame;
} Sequence;
typedef struct Data Data;
typedef struct Callback {
    Data *owner;
    Clip *clip;
    void *model;
    f32 frame, alpha;
} Callback;
struct Data {
    u8 pad[12];
    Clip *clip;
    Model *model;
    s16 unknown14, part;
    u8 pad18[16];
    int rotation[3];
    u8 pad34[24];
    f32 frame;
    s16 tick;
    u8 pad52[6];
    f32 alpha;
    u8 pad5C[4];
    Callback callback;
    u8 pad74[24];
    Sequence *sequence;
};
typedef struct Object {
    u8 pad[24];
    u8 flags, state;
    u8 pad1A[10];
    Data *data;
} Object;
typedef struct Global {
    u8 pad[0x6C];
    u32 flags;
    u8 gap[0x154];
    int count;
} Global;
extern Global battle_state;
extern int battle_mld_add_reference(int);
extern int battle_mld_file_id_release(int);
extern int capture_find_or_setup_texture(int);
extern void battle_model_record_read_chunk_value(void *, void *, int, s16);
extern void battle_command_screen_effect(void *);
extern void battle_deferred_queue_append(void (*)(void *), void *, int);
extern void capture_release_texture(void);
extern void battle_command_task_abort_check(Sequence *, u8 *);
/* Preserve both readiness queries and their separate boolean branches. */
static inline int ready(void) {
    int result;
    if (capture_find_or_setup_texture(1) == 0) {
        if (capture_find_or_setup_texture(1) != 0)
            result = 1;
        else
            result = 0;
    } else
        result = 1;
    return result;
}
/* A zero duration completes immediately; the stored fade floor is -1. */
static inline int fade(Data *data, s16 duration) {
    if (duration == 0)
        return 0;
    data->alpha -= 1.0f / (f32)duration;
    if (data->alpha <= -1.0f) {
        data->alpha = -1.0f;
        return 0;
    }
    return 1;
}
void battle_command_screenshot_task(Object *object) {
    Data *data = object->data;
    switch (object->state) {
    case 0:
        battle_mld_add_reference(data->sequence->resource);
        data->rotation[0] = (int)(182.04444885253906f * data->sequence->rotation[0]);
        data->rotation[1] = (int)(182.04444885253906f * data->sequence->rotation[1]);
        data->rotation[2] = (int)(182.04444885253906f * data->sequence->rotation[2]);
        object->state = 1;
        if (!ready()) {
            object->state = 3;
            return;
        }
    case 1:
        if (data->tick != data->sequence->start)
            break;
        battle_state.flags |= 0x40000000u;
        battle_model_record_read_chunk_value(data->model->resource, &data->clip, 0, data->part);
        data->frame = data->sequence->frame;
        if (!ready()) {
            object->state = 3;
            return;
        }
        object->state = 2;
    case 2:
        if (data->tick == data->sequence->release && data->sequence->release != 0)
            battle_state.flags &= ~0x40000000u;
        if (data->tick >= data->sequence->start) {
            if (data->clip) {
                data->frame += 1.0f;
                if (data->frame >= (f32)data->clip->length - 1.0f) {
                    if (data->sequence->flags & 0x08000000)
                        data->frame = (f32)data->clip->length - 1.0f;
                    else
                        data->frame = 0.0f;
                }
            }
            data->callback.clip = data->clip;
            battle_model_record_read_chunk_value(data->model->resource, &data->callback.model, 1, data->part);
            data->callback.owner = data;
            data->callback.frame = data->frame;
            battle_deferred_queue_append(battle_command_screen_effect, &data->callback, 0);
        }
        if (data->tick >= data->sequence->end) {
            if (!fade(data, data->sequence->fade_duration)) {
                battle_state.flags &= ~0x40000000u;
                object->state = 250;
            }
            data->callback.alpha = data->alpha;
        }
        break;
    case 249:
        battle_state.flags &= ~0x40000000u;
    case 250:
        capture_release_texture();
    case 3:
        battle_mld_file_id_release(data->sequence->resource);
        object->flags |= 0x40;
        --battle_state.count;
        return;
    }
    ++data->tick;
    battle_command_task_abort_check(data->sequence, &object->state);
}

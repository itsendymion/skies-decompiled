typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct EffectCommandStreamRunCommand {
    s16 delay_00;
    s16 kind_02;
    s16 slot_04;
    s16 value_06;
    void *data_08;
} EffectCommandStreamRunCommand;

typedef struct EffectCommandStreamRunShape {
    u8 pad_00[4];
    u32 first_04;
    u32 second_08;
    u8 pad_0C[4];
    u16 flags_10;
    u16 count_12;
    u8 pad_14[2];
    u8 points_16[1];
} EffectCommandStreamRunShape;

typedef struct EffectCommandStreamRunMesh {
    u16 count_00;
    u8 pad_02[6];
    u8 vertices_08[1];
} EffectCommandStreamRunMesh;

typedef struct EffectCommandStreamRunModel {
    EffectCommandStreamRunMesh *mesh_00;
    EffectCommandStreamRunShape *shape_04;
} EffectCommandStreamRunModel;

typedef struct EffectCommandStreamRunSource {
    u8 pad_00[4];
    EffectCommandStreamRunModel *model_04;
    u8 pad_08[0x2C];
} EffectCommandStreamRunSource;

typedef struct EffectCommandStreamRunInstance {
    u16 state_00;
    s16 index_02;
    EffectCommandStreamRunSource *source_04;
    u8 pad_08[0xA0];
    f32 scale_A8;
    s16 index_AC;
    u8 pad_AE[2];
    f32 speed_B0;
} EffectCommandStreamRunInstance;

typedef struct EffectCommandStreamRunRecord {
    u32 active_00;
    EffectCommandStreamRunSource source_04;
    EffectCommandStreamRunModel model_38;
    u8 pad_40[0x10];
    EffectCommandStreamRunMesh *mesh_50;
    EffectCommandStreamRunShape *shape_54;
    u8 mesh_data_58[0x94C0];
    u8 shape_data_9518[0x25F0];
    s32 count_BB08;
    EffectCommandStreamRunInstance *instances_BB0C;
    u8 pad_BB10[0x0C];
} EffectCommandStreamRunRecord;

typedef struct EffectCommandStreamRunBatch {
    u8 pad_00[4];
    EffectCommandStreamRunSource source_04;
    EffectCommandStreamRunModel model_38;
    u8 pad_40[0x10];
    EffectCommandStreamRunMesh *mesh_50;
    EffectCommandStreamRunShape *shape_54;
    u8 mesh_data_58[0xA0];
    u8 shape_data_F8[0x88];
} EffectCommandStreamRunBatch;

typedef struct EffectCommandStreamRunVec2 {
    f32 x;
    f32 y;
    u8 pad_08[0x10];
    f32 scale_18;
} EffectCommandStreamRunVec2;

extern s16 effect_piece_rotation_yxz;
extern s16 effect_model_rotate_yxz;
extern void *effect_transition_scatter_params;
extern s32 effect_transition_command_delay;
extern EffectCommandStreamRunCommand *effect_transition_command_cursor;
extern u16 *effect_transition_root_instance;
extern s32 effect_transition_instance_count;
extern EffectCommandStreamRunInstance *effect_transition_next_instance;
extern EffectCommandStreamRunBatch *effect_transition_next_batch;
extern EffectCommandStreamRunRecord *effect_transition_buffers;
extern EffectCommandStreamRunSource effect_template_object;
extern const f32 lbl_80348BEC;
extern const f32 lbl_80348C08;

extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *destination, int value, u32 size);
extern void fn_80232E94(void *address, u32 size);
extern void effect_vertex_records_build(EffectCommandStreamRunRecord *record, s16 value);
extern s32 effect_strips_split(EffectCommandStreamRunBatch *batch, EffectCommandStreamRunSource *source);
extern void effect_instances_attach(EffectCommandStreamRunRecord *record, EffectCommandStreamRunBatch *batch, s32 count);
extern void effect_springs_randomise(void *target, s32 count, void *data);
extern void effect_records_apply_impulse(EffectCommandStreamRunInstance *instances, s32 count, void *data);
extern void effect_records_advance_angle(EffectCommandStreamRunInstance *instances, s32 count, void *data);
extern s32 game_rand(void);

static inline EffectCommandStreamRunSource *fn_80098084_source(s32 index)
{
    if (index < 0) {
        return &effect_template_object;
    }
    return &effect_transition_buffers[index].source_04;
}

static inline void fn_80098084_attach_instance(EffectCommandStreamRunRecord *record, EffectCommandStreamRunSource *source)
{
    EffectCommandStreamRunInstance *instance;

    instance = effect_transition_next_instance;
    record->active_00 = 1;
    record->count_BB08 = 1;
    record->instances_BB0C = instance;
    effect_transition_next_instance++;
    effect_transition_instance_count++;
    memset(instance, 0, sizeof(EffectCommandStreamRunInstance));
    instance->source_04 = source;
    instance->state_00 = 1;
    fn_80232E94(instance, sizeof(EffectCommandStreamRunInstance));
}

static inline void fn_80098084_bind_shared(EffectCommandStreamRunRecord *record, s32 index)
{
    EffectCommandStreamRunSource *source;
    EffectCommandStreamRunModel *model;

    if (index < 0) {
        source = &effect_template_object;
    } else {
        source = &effect_transition_buffers[index].source_04;
    }
    model = source->model_04;
    fn_80098084_attach_instance(record, source);
    record->mesh_50 = model->mesh_00;
    record->shape_54 = model->shape_04;
}

static inline void fn_80098084_clone_batches(EffectCommandStreamRunSource *source)
{
    EffectCommandStreamRunModel *model;
    EffectCommandStreamRunBatch *batch;
    s32 i;

    batch = effect_transition_next_batch;
    for (i = 0; i < 0x600; i++) {
        batch->mesh_50 = (EffectCommandStreamRunMesh *)batch->mesh_data_58;
        batch->shape_54 = (EffectCommandStreamRunShape *)batch->shape_data_F8;
        batch->source_04.model_04 = &batch->model_38;
        model = source->model_04;
        memcpy(&batch->source_04, source, sizeof(EffectCommandStreamRunSource));
        memcpy(&batch->model_38, model, 0x18);
        memcpy(batch->shape_54, model->shape_04, 0x18);
        memcpy(batch->mesh_50, model->mesh_00, 0x20);
        batch->source_04.model_04 = &batch->model_38;
        batch->model_38.mesh_00 = batch->mesh_50;
        batch->model_38.shape_04 = batch->shape_54;
        batch++;
    }
}

static inline void fn_80098084_spawn_batches(EffectCommandStreamRunRecord *record, s32 index)
{
    EffectCommandStreamRunSource *source;
    s32 count;

    if (index < 0) {
        source = &effect_template_object;
    } else {
        source = &effect_transition_buffers[index].source_04;
    }
    fn_80098084_clone_batches(source);
    count = effect_strips_split(effect_transition_next_batch, source);
    effect_instances_attach(record, effect_transition_next_batch, count);
    effect_transition_next_batch += count;
}

static inline void fn_80098084_scatter_speed(EffectCommandStreamRunRecord *record, EffectCommandStreamRunVec2 *input, s16 index)
{
    s32 count;
    EffectCommandStreamRunInstance *instance;
    s32 i;

    count = record->count_BB08;
    instance = record->instances_BB0C;
    effect_transition_scatter_params = input;
    for (i = 0; i < count; i++) {
        instance->index_AC = index;
        instance->speed_B0 = input->scale_18 * (lbl_80348BEC * (f32)game_rand() - 0.5);
        instance++;
    }
}

void effect_command_stream_run(void)
{
    s16 delay;
    void *data;
    EffectCommandStreamRunRecord *record;
    EffectCommandStreamRunSource *source;
    EffectCommandStreamRunModel *model;
    s32 i;
    EffectCommandStreamRunInstance *entry;
    EffectCommandStreamRunInstance *instance;
    EffectCommandStreamRunCommand *command;
    s16 kind;
    s16 slot;
    s16 value;
    u32 size;
    s32 count;
    f32 speed;

    if (effect_transition_command_cursor == 0) {
        return;
    }
    if (effect_transition_command_delay != 0) {
        effect_transition_command_delay = effect_transition_command_delay - 1;
    }
    if (effect_transition_command_delay > 0) {
        return;
    }
    do {
        command = effect_transition_command_cursor;
        slot = command->slot_04;
        kind = command->kind_02;
        value = command->value_06;
        delay = command->delay_00;
        data = command->data_08;
        effect_transition_command_cursor = command + 1;
        record = &effect_transition_buffers[slot];
        switch (kind) {
        case 0:
            effect_transition_command_cursor = 0;
            return;
        case 7:
            *effect_transition_root_instance = 0;
            break;
        case 2:
            source = fn_80098084_source(value);
            record->mesh_50 = (EffectCommandStreamRunMesh *)record->mesh_data_58;
            record->shape_54 = (EffectCommandStreamRunShape *)record->shape_data_9518;
            record->source_04.model_04 = &record->model_38;
            model = source->model_04;
            memcpy(&record->source_04, source, sizeof(EffectCommandStreamRunSource));
            memcpy(&record->model_38, model, 0x18);
            memcpy(record->shape_54, model->shape_04, 0x18);
            memcpy(record->mesh_50, model->mesh_00, 0x20);
            record->source_04.model_04 = &record->model_38;
            record->model_38.mesh_00 = record->mesh_50;
            record->model_38.shape_04 = record->shape_54;
            size = source->model_04->mesh_00->count_00 * 4;
            memcpy(record->mesh_50->vertices_08, source->model_04->mesh_00->vertices_08, size);
            fn_80232E94(record->mesh_50->vertices_08, size);
            size = (source->model_04->shape_04->count_12 + 1) * 2;
            memcpy(record->shape_54->points_16, source->model_04->shape_04->points_16, size);
            fn_80232E94(record->shape_54->points_16, size);
            instance = effect_transition_next_instance;
            record->active_00 = 1;
            record->count_BB08 = 1;
            record->instances_BB0C = instance;
            effect_transition_next_instance++;
            effect_transition_instance_count++;
            memset(instance, 0, sizeof(EffectCommandStreamRunInstance));
            instance->source_04 = &record->source_04;
            instance->state_00 = 1;
            fn_80232E94(instance, sizeof(EffectCommandStreamRunInstance));
            record->shape_54->flags_10 |= 0x400;
            record->shape_54->first_04 = -1;
            record->shape_54->second_08 = -1;
            break;
        case 3:
            fn_80098084_bind_shared(record, value);
            break;
        case 4:
            effect_vertex_records_build(record, value);
            break;
        case 17:
            speed = (f32)value / lbl_80348C08;
            record->shape_54->first_04 = 0x1FFFFFF;
            record->shape_54->second_08 = 0;
            record->shape_54->flags_10 |= 0x800;
            count = record->count_BB08;
            instance = record->instances_BB0C;
            while (count-- > 0) {
                instance->scale_A8 = speed;
                instance++;
            }
            break;
        case 5:
            fn_80098084_spawn_batches(record, value);
            break;
        case 6:
            effect_springs_randomise(effect_transition_root_instance, 1, data);
            break;
        case 10:
            effect_records_apply_impulse(record->instances_BB0C, record->count_BB08, data);
            break;
        case 16:
            fn_80098084_scatter_speed(record, data, 0);
            break;
        case 11:
            effect_records_advance_angle(record->instances_BB0C, record->count_BB08, data);
            break;
        case 12:
            count = record->count_BB08;
            entry = record->instances_BB0C;
            switch (value) {
            case 0:
                i = 0;
                while (count-- > 0) {
                    entry->index_02 = i;
                    i++;
                    entry++;
                }
                break;
            }
            break;
        case 13:
            effect_springs_randomise(record->instances_BB0C, record->count_BB08, data);
            break;
        case 9:
            effect_piece_rotation_yxz = value;
            break;
        case 8:
            effect_model_rotate_yxz = value;
            break;
        }
    } while (delay == 0);
    effect_transition_command_delay = delay;
}

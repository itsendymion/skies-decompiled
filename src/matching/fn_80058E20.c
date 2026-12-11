typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct BattleCommandParticleBurstTaskTask BattleCommandParticleBurstTaskTask;
typedef struct BattleCommandParticleBurstTaskTable BattleCommandParticleBurstTaskTable;

struct BattleCommandParticleBurstTaskTask {
    void *callback;
    char pad04[0x14];
    u8 flags_18;
    u8 state_19;
    char pad1A[0x0A];
    void *payload_24;
};

typedef struct {
    s16 count_00;
    s16 remaining_02;
    s16 *slots_04;
    void *owner_08;
    void *handle_0C;
    BattleCommandParticleBurstTaskTable *table_10;
} BattleCommandParticleBurstTaskResource;

struct BattleCommandParticleBurstTaskTable {
    char pad00[8];
    u32 model_08;
    char pad0C[4];
    u32 field_10;
    s16 start_14;
    s16 span_16;
    s16 offset_18;
    char pad1A[4];
    s16 stride_1E;
    s16 step_20;
    char pad22[0x12];
    f32 value_34;
    f32 value_38;
    f32 value_3C;
    s16 variant_40;
    char pad42[0x104];
    s16 limit_146;
    f32 base_x_148;
    f32 base_y_14C;
    f32 scale_x_150;
    f32 scale_y_154;
    f32 lower_158;
    f32 upper_15C;
    char pad160[0x24];
    s16 field_184;
};

typedef struct {
    char bytes[0x4C];
} BattleCommandParticleBurstTaskCopy;

typedef struct {
    BattleCommandParticleBurstTaskCopy copy;
    BattleCommandParticleBurstTaskResource *resource_4C;
    u32 model_50;
    s32 marker_54;
} BattleCommandParticleBurstTaskObject;

typedef struct {
    s16 start_00;
    s16 end_02;
    char pad04[4];
    f32 x_08;
    f32 y_0C;
    s16 variant_10;
    char pad12[2];
    f32 scale_14;
    f32 limit_18;
    f32 delta_1C;
    f32 interpolation_20;
    Vec3 fallback_24;
    char pad30[4];
    void *owner_34;
    char pad38[4];
    f32 angle_3C;
    char pad40[0x14];
    BattleCommandParticleBurstTaskTable *table_54;
} BattleCommandParticleBurstTaskChild;

typedef struct {
    BattleCommandParticleBurstTaskCopy copy;
    BattleCommandParticleBurstTaskChild *child_4C;
} BattleCommandParticleBurstTaskPayload;

typedef struct {
    char pad00[0x24];
    BattleCommandParticleBurstTaskPayload *payload_24;
} BattleCommandParticleBurstTaskNode;

typedef struct {
    char pad00[0x1C4];
    s32 count_1C4;
} BattleCommandParticleBurstTaskGlobals;

extern BattleCommandParticleBurstTaskGlobals battle_state;
extern const f32 lbl_80348820;
extern const f32 lbl_80348830;
extern const f32 lbl_80348834;
extern const f32 lbl_8034883C;
extern const f32 lbl_80348848;

extern s32 game_rand(void);
extern BattleCommandParticleBurstTaskNode *battle_task_node_create_counted(void (*callback)(BattleCommandParticleBurstTaskTask *));
extern void arena_allocate_filled(void *destination, s32 size, s32 value);
extern void battle_point_transform_optional(Vec3 *source, Vec3 *destination, void *handle);
extern void battle_vector_copy(Vec3 *source, Vec3 *destination);
extern void battle_mld_add_reference(u32 model);
extern void battle_mld_file_id_release(u32 model);
extern void battle_effect_attachment_matrix_create(u32 value, void *owner, s16 index, void *handle);
extern void battle_effect_attachment_matrix_free(u32 value, void *owner, s16 index, void *handle);
extern void battle_rising_rotated_particle_task(BattleCommandParticleBurstTaskTask *task);
extern void arena_free_list0_clone(void *resource);
extern void battle_command_task_abort_check(void *table, u8 *state);

void battle_command_particle_burst_task(BattleCommandParticleBurstTaskTask *task) {
    BattleCommandParticleBurstTaskObject *object = task->payload_24;
    BattleCommandParticleBurstTaskResource *resource = object->resource_4C;
    s16 outer, inner;
    switch (task->state_19) {
    case 0: {
        battle_mld_add_reference(resource->table_10->model_08);
        battle_effect_attachment_matrix_create(resource->table_10->field_10, resource->owner_08,
                    resource->table_10->field_184, &resource->handle_0C);
        arena_allocate_filled(&resource->slots_04, resource->table_10->limit_146 * 2, 0);
        for (outer = 0; outer < resource->table_10->limit_146; outer++) {
            if (resource->table_10->span_16 == 0)
                resource->slots_04[outer] = resource->table_10->start_14;
            else
                resource->slots_04[outer] = resource->table_10->start_14 +
                                            game_rand() % resource->table_10->span_16;
            if (resource->slots_04[outer] == 0)
                resource->slots_04[outer] = 1;
        }
        resource->remaining_02 = resource->table_10->limit_146;
        task->state_19 = 1;
        ((BattleCommandParticleBurstTaskObject *)task->payload_24)->model_50 = resource->table_10->model_08;
        ((BattleCommandParticleBurstTaskObject *)task->payload_24)->marker_54 = -1;
        break;
    }
    case 1: {
        for (outer = 0; outer < resource->table_10->limit_146; outer++) {
            if (resource->count_00 == resource->slots_04[outer]) {
                Vec3 position, spawn;
                f32 random_x, random_y, random_z, random_w, angle;
                u8 index;
                resource->slots_04[outer] = -1;
                resource->remaining_02--;
                position.x = lbl_80348820;
                position.y = lbl_80348820;
                position.z = lbl_80348820;
                if (resource->handle_0C != 0)
                    battle_point_transform_optional(&position, &spawn, resource->handle_0C);
                else
                    battle_vector_copy(&position, &spawn);
                {
                    f32 random = lbl_80348834 * (f32)game_rand();
                    random_x = resource->table_10->scale_x_150 * random;
                }
                {
                    f32 random = lbl_80348834 * (f32)game_rand();
                    random_y = resource->table_10->scale_y_154 * random;
                }
                random_z = lbl_80348834 * (f32)game_rand();
                random_w = lbl_80348834 * (f32)game_rand();
                angle = lbl_80348834 * (f32)game_rand();
                if (random_w < 0.8f)
                    random_w = 0.8f;
                if (resource->table_10->variant_40 == 8)
                    index = game_rand() % 4;
                else
                    index = resource->table_10->variant_40;
                angle = lbl_80348830 * angle;
                for (inner = 0; inner < resource->table_10->stride_1E; inner++) {
                    BattleCommandParticleBurstTaskNode *node = battle_task_node_create_counted(battle_rising_rotated_particle_task);
                    BattleCommandParticleBurstTaskPayload *payload;
                    BattleCommandParticleBurstTaskChild *child;
                    arena_allocate_filled(&node->payload_24, 0x58, 0);
                    payload = node->payload_24;
                    payload->copy = object->copy;
                    arena_allocate_filled(&payload->child_4C, 0x58, 0);
                    child = payload->child_4C;
                    child->table_54 = resource->table_10;
                    child->owner_34 = resource->owner_08;
                    battle_vector_copy(&spawn, &child->fallback_24);
                    child->start_00 = resource->table_10->step_20 * inner;
                    child->end_02 = resource->table_10->offset_18 +
                                    resource->table_10->step_20 * inner - resource->count_00;
                    child->x_08 = resource->table_10->base_x_148 + random_x;
                    child->y_0C = resource->table_10->base_y_14C + random_y;
                    child->interpolation_20 =
                        resource->table_10->lower_158 - resource->table_10->upper_15C;
                    if (child->interpolation_20 < lbl_80348820)
                        child->interpolation_20 *= lbl_8034883C;
                    child->interpolation_20 *= random_z;
                    if (resource->table_10->lower_158 < resource->table_10->upper_15C)
                        child->interpolation_20 += resource->table_10->lower_158;
                    else
                        child->interpolation_20 += resource->table_10->upper_15C;
                    child->angle_3C = angle;
                    child->variant_10 = index;
                    child->scale_14 = resource->table_10->value_34 * random_w;
                    child->limit_18 = resource->table_10->value_38 * random_w;
                    child->delta_1C = resource->table_10->value_3C * random_w;
                }
            }
        }
        if (resource->remaining_02 <= 0)
            task->state_19 = 250;
        break;
    }
    case 249:
    case 250:
        battle_mld_file_id_release(resource->table_10->model_08);
        battle_effect_attachment_matrix_free(resource->table_10->field_10, resource->owner_08,
                    resource->table_10->field_184, &resource->handle_0C);
        if (resource->slots_04 != 0)
            arena_free_list0_clone(resource->slots_04);
        arena_free_list0_clone(resource);
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    default:
        break;
    }
    resource->count_00++;
    battle_command_task_abort_check(resource->table_10, &task->state_19);
}

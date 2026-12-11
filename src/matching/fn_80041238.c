typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct BattleProjectileSpawnerTaskAngles {
    u32 x;
    u32 y;
    u32 z;
} BattleProjectileSpawnerTaskAngles;

typedef struct BattleProjectileSpawnerTaskRecord {
    u32 words[4];
} BattleProjectileSpawnerTaskRecord;

typedef struct BattleProjectileSpawnerTaskCallbackState {
    char pad0[6];
    s16 flags;
} BattleProjectileSpawnerTaskCallbackState;

typedef struct BattleProjectileSpawnerTaskResource {
    s16 current;
    s16 tick;
    char pad4[4];
    void *handle;
    void *source;
    BattleProjectileSpawnerTaskRecord record;
    u32 flags;
    s16 start;
    s16 end;
    s16 value;
    s16 step;
    s16 value2;
    s16 index;
    Vec3f position;
    Vec3f angles;
    float scale;
    Vec3f vector4C;
    Vec3f source58;
    s16 value64;
    s16 value66;
    Vec3f source68;
    s16 value74;
    s16 value76;
    float scale78;
    s16 value7C;
    s16 value7E;
    s16 value80;
    s16 value82;
    s16 divisor84;
    s16 value86;
    s16 value88;
} BattleProjectileSpawnerTaskResource;

typedef struct BattleProjectileSpawnerTaskChild {
    char pad0[4];
    void *handle;
    char pad8[0x14];
    BattleProjectileSpawnerTaskRecord record;
    u32 flags2C;
    char pad30[2];
    s16 value32;
    char pad34[2];
    s16 value36;
    s16 value38;
    s16 value3A;
    Vec3f vector3C;
    float value48;
    float value4C;
    float value50;
    float value54;
    float value58;
    float value5C;
    Vec3f vector60;
    Vec3f vector6C;
    s16 value78;
    s16 value7A;
    Vec3f vector7C;
    char pad88[0x10];
    s16 value98;
    s16 value9A;
    float value9C;
    s16 valueA0;
    s16 valueA2;
    s16 valueA4;
    s16 valueA6;
    s16 valueA8;
    s16 valueAA;
} BattleProjectileSpawnerTaskChild;

typedef struct BattleProjectileSpawnerTaskSnapshot {
    char bytes[0x4C];
} BattleProjectileSpawnerTaskSnapshot;

typedef struct BattleProjectileSpawnerTaskPayload {
    BattleProjectileSpawnerTaskSnapshot snapshot;
    BattleProjectileSpawnerTaskResource *resource;
    u32 handle;
    int handleStatus;
} BattleProjectileSpawnerTaskPayload;

typedef struct BattleProjectileSpawnerTaskOutputPayload {
    BattleProjectileSpawnerTaskSnapshot snapshot;
    BattleProjectileSpawnerTaskChild *child;
} BattleProjectileSpawnerTaskOutputPayload;

typedef struct BattleProjectileSpawnerTaskTask {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1A[0x0A];
    BattleProjectileSpawnerTaskPayload *payload;
} BattleProjectileSpawnerTaskTask;

typedef struct BattleProjectileSpawnerTaskNode {
    char pad0[0x24];
    BattleProjectileSpawnerTaskOutputPayload *payload;
} BattleProjectileSpawnerTaskNode;

typedef struct BattleProjectileSpawnerTaskGlobals {
    char pad0[0x1C4];
    int queued;
} BattleProjectileSpawnerTaskGlobals;

extern BattleProjectileSpawnerTaskGlobals battle_state;
extern const double lbl_80348650;
extern const double lbl_80348668;
extern const double lbl_80348670;

extern int battle_mld_add_reference(int value);
extern int battle_mld_file_id_release(int value);
extern int battle_command_task_abort_check(BattleProjectileSpawnerTaskCallbackState *object, u8 *state);
extern void battle_effect_attachment_matrix_create(u32 flags, void *object, u32 value, void **handle);
extern void battle_point_transform_optional(Vec3f *source, Vec3f *destination, void *handle);
extern void battle_object_copy_registry_position(void *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void battle_vector_subtract(Vec3f *first, Vec3f *second, Vec3f *difference);
extern void battle_vector_normalise(Vec3f *vector);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void arena_allocate_filled(void *out, int size, int value);
extern void battle_motion_matrix_remove_by_node(void *source, void *destination, u16 value);
extern void arena_free_list0_clone(void *value);
extern BattleProjectileSpawnerTaskNode *battle_task_node_create_counted(void (*callback)(void));
extern void battle_model_projectile_task(void);

void battle_projectile_spawner_task(BattleProjectileSpawnerTaskTask *task) {
    BattleProjectileSpawnerTaskPayload *payload = task->payload;
    BattleProjectileSpawnerTaskResource *resource = payload->resource;

    switch (task->state) {
    case 0:
        battle_mld_add_reference(resource->record.words[2]);
        task->state = 1;
        task->payload->handle = resource->record.words[2];
        task->payload->handleStatus = -1;
        /* fall through */
    case 1:
        if (resource->current < resource->start) {
            break;
        }
        task->state = 3;
        battle_effect_attachment_matrix_create(resource->flags, resource->handle, resource->index,
                    &resource->source);
        break;

    case 3:
        if (resource->current >= resource->end) {
            task->state = 0xFA;
        } else if ((resource->tick % resource->divisor84) == 0) {
            Vec3f third;
            Vec3f second;
            Vec3f fourth;
            BattleProjectileSpawnerTaskAngles first;
            BattleProjectileSpawnerTaskNode *node;
            BattleProjectileSpawnerTaskOutputPayload *output;
            BattleProjectileSpawnerTaskChild *child;

            battle_point_transform_optional(&resource->position, &third, resource->source);
            battle_object_copy_registry_position(resource->handle, &second);
            direction_angles_from_a_to_b(&first, &second, &third);
            battle_vector_subtract(&third, &second, &fourth);
            battle_vector_normalise(&fourth);

            node = battle_task_node_create_counted(battle_model_projectile_task);
            arena_allocate_filled(&node->payload, 0x58, 0);
            output = node->payload;
            output->snapshot = payload->snapshot;
            arena_allocate_filled(&output->child, 0xAC, 0);
            child = output->child;
            child->handle = resource->handle;
            child->record = resource->record;
            child->flags2C = resource->flags;
            child->flags2C &= ~0xFU;
            child->flags2C |= 1;
            child->value32 = resource->value;
            child->value36 = resource->step;
            child->value38 = resource->value2;
            child->value3A = resource->index;
            battle_vector_copy(&third, &child->vector3C);
            child->value48 = (float)((lbl_80348668 * (double)(s32)(u16)first.x) /
                                      lbl_80348670);
            child->value4C = (float)((lbl_80348668 * (double)(s32)(u16)first.y) /
                                      lbl_80348670);
            child->value50 = (float)((lbl_80348668 * (double)(s32)(u16)first.z) /
                                      lbl_80348670);
            child->value54 = fourth.x * resource->scale;
            child->value58 = fourth.y * resource->scale;
            child->value5C = fourth.z * resource->scale;
            battle_vector_copy(&resource->vector4C, &child->vector60);
            battle_vector_copy(&resource->source58, &child->vector6C);
            child->value78 = resource->value64;
            child->value7A = resource->value66;
            battle_vector_copy(&resource->source68, &child->vector7C);
            if (resource->tick == 0) {
                child->value98 = resource->value74;
                child->value9A = resource->value76;
            }
            child->value9C = resource->scale78;
            child->valueA0 = resource->value7C;
            child->valueA2 = resource->value7E;
            child->valueA4 = resource->value80;
            child->valueA6 = resource->value82;
            child->valueA8 = resource->value86;
            child->valueAA = resource->value88;
        }
        resource->tick++;
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(resource->record.words[2]);
        {
            s16 index = resource->index;
            void *handle = resource->handle;
            u32 flags = resource->flags;

            if (resource->source != 0) {
                switch (flags & 0xF) {
                case 0:
                case 4:
                case 5:
                    break;
                default:
                    battle_motion_matrix_remove_by_node(resource->source,
                        *(void **)((char *)*(void **)((char *)*(void **)((char *)handle + 0x24) + 0x4C) + 0x154),
                        (u16)index);
                    break;
                }
                arena_free_list0_clone(resource->source);
            }
        }
        arena_free_list0_clone(resource);
        task->flags |= 0x40;
        battle_state.queued--;
        return;

    default:
        break;
    }

    resource->current++;
    battle_command_task_abort_check((BattleProjectileSpawnerTaskCallbackState *)&resource->record, &task->state);
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct BattleParticleGroupSpawnTwoLevelTask BattleParticleGroupSpawnTwoLevelTask;
typedef struct BattleParticleGroupSpawnTwoLevelTable BattleParticleGroupSpawnTwoLevelTable;

struct BattleParticleGroupSpawnTwoLevelTask {
    void *callback;
    char pad04[0x12];
    s16 field_16;
    u8 flags_18;
    u8 state_19;
    char pad1A[0x0A];
    void *payload_24;
};

typedef struct {
    s16 count_00;
    char pad02[0x2];
    void *owner_04;
    char pad08[0x84];
    BattleParticleGroupSpawnTwoLevelTable *table_8C;
} BattleParticleGroupSpawnTwoLevelResource;

struct BattleParticleGroupSpawnTwoLevelTable {
    char pad00[6];
    s16 flags_06;
    u32 magic_08;
    char pad0C[0x08];
    s16 start_14;
    s16 span_16;
    s16 offset_18;
    s16 pad_1A;
    s16 stride_1C;
    s16 angle_1E;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    f32 value_2C;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    s16 value_3C;
    char pad3E[0x104];
    s16 limit_142;
    f32 scale_144;
    f32 scale_148;
    f32 scale_14C;
    f32 scale_150;
    f32 lower_154;
    f32 upper_158;
};

typedef struct {
    char bytes[0x4C];
} BattleParticleGroupSpawnTwoLevelCopy;

typedef struct {
    BattleParticleGroupSpawnTwoLevelCopy copy;
    BattleParticleGroupSpawnTwoLevelResource *resource_4C;
} BattleParticleGroupSpawnTwoLevelObject;

typedef struct {
    char pad00[0x4];
    void *owner_04;
    char pad08[0x8];
    f32 angle_10;
    f32 phase_14;
    char pad18[0x08];
    void *table_20;
    s16 index_24;
    s16 start_26;
    s16 end_28;
    f32 x_2C;
    f32 y_30;
    f32 z_34;
    f32 scale_38;
    f32 scale_3C;
} BattleParticleGroupSpawnTwoLevelChild;

typedef struct {
    BattleParticleGroupSpawnTwoLevelCopy copy;
    BattleParticleGroupSpawnTwoLevelChild *child_4C;
} BattleParticleGroupSpawnTwoLevelPayload;

typedef struct {
    char pad00[0x24];
    BattleParticleGroupSpawnTwoLevelPayload *payload_24;
} BattleParticleGroupSpawnTwoLevelNode;

typedef struct {
    char pad00[0x1C4];
    s32 count_1C4;
} BattleParticleGroupSpawnTwoLevelGlobals;

extern BattleParticleGroupSpawnTwoLevelGlobals battle_state;

extern s32 game_rand(void);
extern BattleParticleGroupSpawnTwoLevelNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *destination, s32 size, s32 value);
extern void battle_drifting_sprite_task(void);
extern void arena_free_list0_clone(void *resource);
extern void battle_command_task_abort_check(void *resource, u8 *state);

void battle_particle_group_spawn_two_level(BattleParticleGroupSpawnTwoLevelTask *task) {
    BattleParticleGroupSpawnTwoLevelObject *object = task->payload_24;
    BattleParticleGroupSpawnTwoLevelResource *resource = object->resource_4C;
    switch (task->state_19) {
    case 0:
        if (resource->count_00 >= resource->table_8C->start_14) {
            s16 outer, inner;
            for (outer = 0; outer < resource->table_8C->limit_142; outer++) {
                s16 base;
                f32 random_x, random_y, random_z, random_w, angle;
                u8 index;
                if (resource->table_8C->span_16 != 0)
                    base = game_rand() % resource->table_8C->span_16;
                else
                    base = 0;
                {
                    f32 random = 0.000030517578125f * (f32)game_rand();
                    random_x = resource->table_8C->scale_14C * random;
                }
                {
                    f32 random = 0.000030517578125f * (f32)game_rand();
                    random_y = resource->table_8C->scale_150 * random;
                }
                random_z = 0.000030517578125f * (f32)game_rand();
                random_w = 0.000030517578125f * (f32)game_rand();
                angle = 0.000030517578125f * (f32)game_rand();
                if (random_w < 0.8f)
                    random_w = 0.8f;
                if (resource->table_8C->value_3C == 8)
                    index = game_rand() % 4;
                else
                    index = resource->table_8C->value_3C;
                angle = 360.0f * angle;
                for (inner = 0; inner < resource->table_8C->stride_1C; inner++) {
                    BattleParticleGroupSpawnTwoLevelNode *node = battle_task_node_create_counted(battle_drifting_sprite_task);
                    BattleParticleGroupSpawnTwoLevelPayload *payload;
                    BattleParticleGroupSpawnTwoLevelChild *child;
                    arena_allocate_filled(&node->payload_24, 0x58, 0);
                    payload = node->payload_24;
                    payload->copy = object->copy;
                    arena_allocate_filled(&payload->child_4C, 0x48, 0);
                    child = payload->child_4C;
                    child->table_20 = resource->table_8C;
                    child->owner_04 = resource->owner_04;
                    child->start_26 = base + resource->table_8C->angle_1E * inner;
                    child->end_28 =
                        resource->table_8C->angle_1E * inner + base +
                        (resource->table_8C->offset_18 - resource->table_8C->start_14);
                    child->x_2C = resource->table_8C->scale_144 + random_x;
                    child->y_30 = resource->table_8C->scale_148 + random_y;
                    child->angle_10 =
                        resource->table_8C->lower_154 - resource->table_8C->upper_158;
                    if (child->angle_10 < 0.0f)
                        child->angle_10 *= -1.0f;
                    child->angle_10 *= random_z;
                    if (resource->table_8C->lower_154 < resource->table_8C->upper_158)
                        child->angle_10 += resource->table_8C->lower_154;
                    else
                        child->angle_10 += resource->table_8C->upper_158;
                    child->phase_14 = angle;
                    child->index_24 = index;
                    child->z_34 = resource->table_8C->value_30 * random_w;
                    child->scale_38 = resource->table_8C->value_34 * random_w;
                    child->scale_3C = resource->table_8C->value_38 * random_w;
                }
            }
            task->state_19 = 250;
            return;
        }
        switch (resource->table_8C->magic_08) {
        case 0x19729:
            resource->table_8C->flags_06 |= 0x2000;
            break;
        }
        break;
    case 249:
    case 250:
        arena_free_list0_clone(resource);
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    default:
        break;
    }
    resource->count_00++;
    battle_command_task_abort_check(resource->table_8C, &task->state_19);
}

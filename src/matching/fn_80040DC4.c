typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleHomingProjectileSpriteTaskConfig {
    char pad0[8];
    u32 resource;
    char pad0C[4];
    u32 flags;
    char pad14[2];
    s16 start;
    s16 end;
    s16 initialFlag;
    s16 fadeDuration;
    s16 index;
    Vec3f position;
    f32 scale;
    f32 step;
    s16 threshold;
    s16 pad36;
    f32 limit;
    f32 initial;
    s16 lower;
    s16 upper;
    s16 pad44;
    s16 angleBase;
    char pad48[0xFE];
    s16 angleX;
    s16 angleY;
} BattleHomingProjectileSpriteTaskConfig;

typedef struct BattleHomingProjectileSpriteTaskPayload {
    u32 field0;
    u32 field4;
    void *field8;
    u32 fieldC;
    u32 field10;
    u32 field14;
    u32 field18;
    Vec3f position;
    f32 field28;
    f32 field2C;
    void *field30;
    f32 scale;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    void *resource;
    u32 field50;
    s32 field54;
    f32 field58;
} BattleHomingProjectileSpriteTaskPayload;

typedef struct BattleHomingProjectileSpriteTaskResource {
    s16 current;
    s16 tick;
    void *handle;
    void *object;
    f32 intensity;
    s16 angle;
    s16 pad12;
    f32 value14;
    Vec3f position;
    Vec3f velocity;
    s16 value30;
    BattleHomingProjectileSpriteTaskConfig *config;
} BattleHomingProjectileSpriteTaskResource;

typedef struct BattleHomingProjectileSpriteTaskTask {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1A[0x0A];
    BattleHomingProjectileSpriteTaskPayload *payload;
} BattleHomingProjectileSpriteTaskTask;

typedef struct BattleHomingProjectileSpriteTaskGlobals {
    char pad0[0x1C4];
    s32 queued;
} BattleHomingProjectileSpriteTaskGlobals;

extern BattleHomingProjectileSpriteTaskGlobals battle_state;
extern const f32 lbl_80348638;
extern const f32 lbl_80348648;

extern const f32 lbl_8034863C;
extern const f32 lbl_80348658;
extern const f32 lbl_80348660;

extern int battle_mld_add_reference(int value);
extern int battle_mld_file_id_release(int value);
extern int battle_command_task_abort_check(void *object, u8 *state);

extern s16 battle_effect_keyframe_value(s16 angle, s16 *value, s16 min, s16 max);

extern void battle_vector_copy(Vec3f *source, Vec3f *destination);

extern int float_store_zero_return_one(f32 *vector, f32 x, f32 z);
extern void battle_effect_draw_quad(int variant, BattleHomingProjectileSpriteTaskPayload *source, s16 count, void *arg0,
                        void *arg1, int arg2, f32 intensity);
extern int game_rand(void);

extern void arena_free_list0_clone(void *value);

void battle_homing_projectile_sprite_task(BattleHomingProjectileSpriteTaskTask *task) {
    BattleHomingProjectileSpriteTaskPayload *payload = task->payload;
    BattleHomingProjectileSpriteTaskResource *resource = (BattleHomingProjectileSpriteTaskResource *)payload->resource;
    f32 result;

    switch (task->state) {
    case 0:
        battle_mld_add_reference(resource->config->resource);
        task->state = 1;
        task->payload->field50 = resource->config->resource;
        task->payload->field54 = -1;
        /* fall through */
    case 1:
        if (resource->config->initialFlag != 0) {
            resource->intensity = lbl_80348648;
        } else {
            resource->intensity = lbl_80348638;
        }
        resource->value14 = resource->config->initial;
        if (resource->config->lower >= resource->config->upper) {
            resource->config->upper = resource->config->start;
        }
        task->state = 3;
        goto run_state3;

    case 2:
        goto advance;

    case 3:
    case 4:
    run_state3:
        if (resource->intensity < lbl_80348638 && resource->current < resource->value30) {
            f32 amount = lbl_80348658 / (f32)(s32)resource->config->initialFlag;
            resource->intensity += amount;
            if (resource->intensity > lbl_80348638) {
                resource->intensity = lbl_80348638;
            }
        }
        if (resource->current >= resource->value30) {
            if (resource->config->fadeDuration != 0) {
                resource->intensity -= 1.0f / (f32)(s32)resource->config->fadeDuration;
                if (resource->intensity <= -1.0f) {
                    resource->intensity = -1.0f;
                    task->state = 0xFA;
                }
            } else {
                task->state = 0xFA;
            }
        }

        battle_vector_copy(&resource->position, &payload->position);
        if (resource->value14 < resource->config->limit &&
            resource->current >= resource->config->threshold) {
            resource->value14 += resource->config->step;
        }
        resource->angle = battle_effect_keyframe_value(resource->tick, &resource->config->angleBase,
                                      resource->config->angleX, resource->config->angleY);
        {
            int variant = 0;
            if (resource->config->flags & 0x20000000) {
                variant = 1;
            }
            if (resource->angle < 0) {
                resource->angle = 0;
            }
            payload->scale = resource->value14;
            {
                int effectType;
                if (resource->config->flags & 0x00000080) {
                    effectType = 1;
                } else if (resource->config->flags & 0x00000040) {
                    effectType = 2;
                } else if (resource->config->flags & 0x00000010) {
                    effectType = 3;
                } else {
                    effectType = 0;
                }
                battle_effect_draw_quad(variant, payload, resource->angle, 0, 0, effectType,
                            resource->intensity);
            }
        }
        if (resource->current >= resource->config->lower &&
            resource->current < resource->config->upper) {
            resource->position.x += resource->velocity.x;
            resource->position.y += resource->velocity.y;
            resource->position.z += resource->velocity.z;
        }
        switch (task->state) {
        case 3:
            goto random_block;
        default:
            goto advance_tick;
        }
    random_block: {
        float_store_zero_return_one(&result, payload->position.x, payload->position.z);
        if (payload->position.y < result) {
            payload->position.y = resource->value14;
            {
                resource->velocity.x = (lbl_8034863C * (f32)game_rand()) * lbl_80348660;
            }
            if (game_rand() % 2 != 0) {
                resource->velocity.x *= lbl_80348648;
            }
            {
                resource->velocity.z = (lbl_8034863C * (f32)game_rand()) * lbl_80348660;
            }
            if (game_rand() % 2 != 0) {
                resource->velocity.z *= lbl_80348648;
            }
            resource->velocity.y = lbl_80348638;
            task->state = 4;
        }
    }
    advance_tick:
        resource->tick++;
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(resource->config->resource);
        arena_free_list0_clone(resource);
        task->flags |= 0x40;
        battle_state.queued--;
        return;

    default:
        goto advance;
    }

advance:
    resource->current++;
    battle_command_task_abort_check(resource->config, &task->state);
}

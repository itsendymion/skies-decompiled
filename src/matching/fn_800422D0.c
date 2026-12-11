typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef enum BattleDriftingSpriteTaskResource {
    FN800422D0_RESOURCE_19729 = 0x19729
} BattleDriftingSpriteTaskResource;

typedef struct BattleDriftingSpriteTaskObject {
    char pad0[0x1C];
    f32 value1C;
    f32 value20;
    f32 value24;
    char pad28[0xC];
    f32 value34;
    char pad38[0x2C];
} BattleDriftingSpriteTaskObject;

typedef struct BattleDriftingSpriteTaskConfig {
    char pad0[0x6];
    s16 resourceFlags06;
    BattleDriftingSpriteTaskResource resource;
    char padC[4];
    u32 flags;
    char pad14[6];
    s16 divisor;
    char pad1C[4];
    f32 value20;
    f32 value24;
    f32 value28;
    f32 value2C;
    char pad30[0xE];
    s16 effectTable3E[0x80];
    s16 value13E;
    s16 value140;
    char pad142[0x1A];
    s16 value15C;
    char pad15E[2];
    Vec3f vector160;
} BattleDriftingSpriteTaskConfig;

typedef struct BattleDriftingSpriteTaskState {
    s16 current;
    s16 tick;
    void *angleContext;
    char pad8[4];
    u8 count;
    u8 divisor;
    char padE[2];
    f32 value10;
    f32 value14;
    s16 result18;
    char pad1A[6];
    BattleDriftingSpriteTaskConfig *config20;
    s16 frame24;
    s16 end26;
    s16 threshold28;
    char pad2A[2];
    f32 offset2C;
    f32 offset30;
    f32 value34;
    f32 value38;
    f32 step3C;
    s16 value40;
    char pad42[2];
    f32 value44;
} BattleDriftingSpriteTaskState;

typedef struct BattleDriftingSpriteTaskPayload {
    char pad0[0x1C];
    f32 value1C;
    f32 value20;
    f32 value24;
    char pad28[0xC];
    f32 value34;
    char pad38[0x14];
    BattleDriftingSpriteTaskState *state4C;
    u32 resource50;
    s32 resource54;
} BattleDriftingSpriteTaskPayload;

typedef struct BattleDriftingSpriteTaskTask {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1A[0xA];
    BattleDriftingSpriteTaskPayload *payload24;
} BattleDriftingSpriteTaskTask;

typedef struct BattleDriftingSpriteTaskGlobals {
    char pad0[0x1C4];
    s32 queued;
} BattleDriftingSpriteTaskGlobals;

extern BattleDriftingSpriteTaskGlobals battle_state;
extern const f32 lbl_8034863C;
extern const f32 lbl_80348648;
extern const f32 lbl_80348658;
extern const f32 lbl_80348660;
extern const f32 lbl_80348680;

extern void battle_mld_add_reference(u32 resource);
extern void battle_mld_file_id_release(u32 resource);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_object_local_to_world(Vec3f *source, Vec3f *destination, void *context);
extern void battle_actor_transform_point_by_record(Vec3f *source, Vec3f *destination, void *context);
extern void battle_character_transform_point(Vec3f *source, Vec3f *destination, void *context);
extern void battle_camera_offset_from_two_points(void *object, Vec3f *first, Vec3f *second,
                        f32 value10, f32 value14);
extern int game_rand(void);
extern s16 battle_effect_keyframe_value(s16 value, s16 *table, s16 first, s16 second);
extern void battle_effect_draw_quad(int variant, void *object, s16 count,
                        void *arg0, s16 frame, int mode, f32 intensity);
extern void arena_free_list0_clone(void *object);
extern int battle_command_task_abort_check(void *object, u8 *state);

#pragma fp_contract on

void battle_drifting_sprite_task(BattleDriftingSpriteTaskTask *task) {
    BattleDriftingSpriteTaskPayload *payload = task->payload24;
    BattleDriftingSpriteTaskState *state = payload->state4C;
    int variant;
#define config (state->config20)

    switch (task->state) {
    case 0:
        battle_mld_add_reference(config->resource);
        task->state = 1;
        task->payload24->resource50 = config->resource;
        task->payload24->resource54 = -1;
        /* fall through */
    case 1:
        {
            Vec3f first;
            Vec3f second;
        if (state->current >= state->end26) {
            state->value40 = config->value15C;
            state->value40 = 0xFF;
            state->count = state->value40;
            state->value44 = config->value28;
            state->divisor = state->count / config->divisor;
            switch (config->flags & 0xF) {
            case 1:
                battle_vector_copy(&config->vector160, &first);
                battle_vector_copy(&config->vector160, &second);
                break;
            case 0:
                battle_object_local_to_world(&config->vector160, &first, state->angleContext);
                battle_object_local_to_world(&config->vector160, &second, state->angleContext);
                break;
            case 4:
                battle_actor_transform_point_by_record(&config->vector160, &first, state->angleContext);
                battle_actor_transform_point_by_record(&config->vector160, &second, state->angleContext);
                break;
            case 5:
                battle_character_transform_point(&config->vector160, &first, state->angleContext);
                battle_character_transform_point(&config->vector160, &second, state->angleContext);
                break;
            default:
                break;
            }
            first.z -= state->offset2C;
            second.z += state->offset2C;
            first.y += state->offset30;
            second.y += state->offset30;
            battle_camera_offset_from_two_points(&payload->value1C, &first, &second,
                        state->value10, state->value14);
            task->state = 3;
        }
        switch (config->resource) {
        case FN800422D0_RESOURCE_19729:
            config->resourceFlags06 |= 0x2000;
            break;
        default:
            break;
        }
        break;
        }

    case 3:
        {
        if (state->threshold28 >= 0 && state->current >= state->threshold28) {
            task->state = 0xFA;
        } else {
            variant = 0;
            if (state->current >= state->threshold28 - config->divisor) {
                if (state->count >= state->divisor) {
                    state->count -= state->divisor;
                } else {
                    state->count = 0;
                    task->state = 0xFA;
                }
            }
            state->value34 += state->step3C;
            if (state->value34 >= state->value38) {
                state->value34 = state->value38;
            }
            {
                f32 intensity = lbl_80348658;
                if ((lbl_8034863C * (f32)game_rand()) >= lbl_80348660) {
                    intensity *= lbl_80348648;
                }
                payload->value1C = payload->value1C + intensity *
                    (config->value24 *
                     (lbl_8034863C * (f32)game_rand()));
                payload->value20 += state->value44;
                if ((lbl_8034863C * (f32)game_rand()) >= lbl_80348660) {
                    intensity *= lbl_80348648;
                }
                payload->value24 = payload->value24 + intensity *
                    (config->value2C *
                     (lbl_8034863C * (f32)game_rand()));
                state->value44 += config->value20;
            }
            variant = 0;
            state->result18 = battle_effect_keyframe_value(state->tick, config->effectTable3E,
                                          config->value13E, config->value140);
            if (config->flags & 0x20000000U) {
                variant = 1;
            }
            if (state->result18 < 0) {
                state->result18 = 0;
            }
            payload->value34 = state->value34;
            {
                u32 flags = config->flags;
                int mode;
                if (flags & 0x80) {
                    mode = 1;
                } else if (flags & 0x40) {
                    mode = 2;
                } else if (flags & 0x10) {
                    mode = 3;
                } else {
                    mode = 0;
                }
                battle_effect_draw_quad(variant, payload,
                            state->result18, 0, state->frame24, mode,
                            lbl_80348648 + ((f32)state->count /
                                            lbl_80348680));
            }
        }
        state->tick++;
        break;
        }

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(config->resource);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }

    state->current++;
    battle_command_task_abort_check(config, &task->state);
}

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

typedef struct PayloadObject {
    char pad_00[4];
    u32 limit;
} PayloadObject;

typedef struct Payload {
    u32 field_00;
    u32 field_04;
    PayloadObject *field_08;
    u8 field_0c;
    u8 field_0d;
    char pad_0e[2];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    Vec3f position;
    u32 field_28;
    u32 field_2c;
    void *field_30;
    f32 scale;
    char pad_38[0x14];
    void *state;
    u32 handle;
    s32 handle_status;
} Payload;

typedef struct Task {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1a[0xa];
    Payload *payload;
} Task;

typedef struct ObjectLeaf {
    char pad_00[0x154];
    void *field_154;
} ObjectLeaf;

typedef struct ObjectMid {
    char pad_00[0x4c];
    ObjectLeaf *field_4c;
} ObjectMid;

typedef struct Object {
    char pad_00[0x24];
    ObjectMid *field_24;
} Object;

typedef struct State {
    s16 current;
    char pad_02[2];
    Object *object;
    void *handle;
    u8 alpha;
    u8 alpha_step;
    char pad_0e[0xe];
    s16 count;
    char pad_1e[2];
    char pad_20[8];
    u32 resource;
    char pad_2c[4];
    u32 flags;
    s16 end;
    s16 delay;
    s16 divisor;
    s16 index;
    Vec3f position;
    char pad_48[4];
    f32 scale;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    f32 timer;
    f32 limit;
    f32 step;
    s16 frame;
    s16 frame_limit;
} State;

typedef struct Globals {
    char pad_00[0x1c4];
    s32 queued;
} Globals;

extern Globals battle_state;
extern const f32 lbl_8034863C;
extern const f32 lbl_80348648;

extern const f32 lbl_80348658;
extern const f32 lbl_80348660;

extern const f32 lbl_80348680;
extern int game_rand(void);
extern void *battle_mld_add_reference(s32 size);
extern void *battle_mld_file_id_release(s32 size);
extern void *arena_allocate_tracked(s32 size);
extern void battle_motion_matrix_push(void *handle, void *resource, u16 index, u8 state);
extern void battle_point_transform_optional(Vec3f *input, Vec3f *output, void *object);
extern void battle_character_aim_at_last_node(Vec3f *input, Vec3f *output, void *object);
extern void battle_object_local_to_world(Vec3f *input, Vec3f *output, void *object);
extern void battle_actor_transform_point_by_record(Vec3f *input, Vec3f *output, void *object);
extern void battle_character_transform_point(Vec3f *input, Vec3f *output, void *object);
extern void battle_vector_copy(Vec3f *input, Vec3f *output);
extern void battle_motion_matrix_remove_by_node(void *handle, void *object, u16 index);
extern void battle_effect_draw_quad(int variant, Payload *payload, s16 count, void *arg0, s16 frame,
                        int mode, f32 intensity);

extern void arena_free_list0_clone(void *resource);
extern void battle_command_task_abort_check(void *callback, u8 *state);

void battle_drifting_animated_sprite_task(Task *task) {
    Payload *payload = task->payload;
    State *state = (State *)payload->state;

    switch (task->state) {
    case 0:
        battle_mld_add_reference((s32)state->resource);
        task->state = 1;
        task->payload->handle = state->resource;
        task->payload->handle_status = -1;
    case 1:
        if (state->current < state->end) {
            break;
        }
        task->state = 2;
        if ((state->flags & 0xf) == 2) {
            state->handle = arena_allocate_tracked(0x40);
            battle_motion_matrix_push(state->handle, state->object->field_24->field_4c->field_154,
                        (u16)state->index, 0);
        }
        if (state->frame_limit == 0 || state->frame_limit > 0xff) {
            state->frame_limit = 0xff;
        }
        state->alpha = (u8)state->frame_limit;
        state->alpha_step = (u8)(state->alpha / state->divisor);
        break;
    case 2:
        task->state = 3;
        if (state->handle != 0) {
            battle_motion_matrix_remove_by_node(state->handle, state->object->field_24->field_4c->field_154,
                        (u16)state->index);
            battle_point_transform_optional(&state->position, &payload->position, state->handle);
            arena_free_list0_clone(state->handle);
        } else {
            switch (state->flags & 0xf) {
            case 3:
                battle_character_aim_at_last_node(&state->position, &payload->position, state->object);
                break;
            case 0:
                battle_object_local_to_world(&state->position, &payload->position, state->object);
                break;
            case 4:
                battle_actor_transform_point_by_record(&state->position, &payload->position, state->object);
                break;
            case 5:
                battle_character_transform_point(&state->position, &payload->position, state->object);
                break;
            case 1:
                battle_vector_copy(&state->position, &payload->position);
                break;
            default:
                break;
            }
        }
        {
            f32 random = lbl_8034863C * (f32)game_rand();
            state->count = (s16)((f32)(payload->field_08->limit - 1) * random);
        }
        break;
    case 3: {
        s16 delay = state->delay;
        if (delay >= 0 && state->current >= delay) {
            task->state = 0xfa;
        } else {
            if (state->current >= state->delay - state->divisor) {
                if (state->alpha >= state->alpha_step) {
                    state->alpha -= state->alpha_step;
                } else {
                    state->alpha = 0;
                    task->state = 0xfa;
                }
            }
            state->timer += state->step;
            if (state->timer >= state->limit) {
                state->timer = state->limit;
            }
            {
                f32 random_scale = lbl_80348658;
                if ((lbl_8034863C * (f32)game_rand()) >= lbl_80348660) {
                    random_scale *= lbl_80348648;
                }
                payload->position.x =
                    payload->position.x +
                    random_scale * (state->velocity_x * (lbl_8034863C * (f32)game_rand()));
                payload->position.y += state->velocity_y;
                if ((lbl_8034863C * (f32)game_rand()) >= lbl_80348660) {
                    random_scale *= lbl_80348648;
                }
                payload->position.z =
                    payload->position.z +
                    random_scale * (state->velocity_z * (lbl_8034863C * (f32)game_rand()));
                state->velocity_y += state->scale;
            }
            {
                int variant = 0;
                if ((state->flags & 0x20000000) != 0) {
                    variant = 1;
                }
                if (state->count < 0) {
                    state->count = 0;
                }
                payload->scale = state->timer;
                state->count++;
                if ((u32)state->count >= payload->field_08->limit) {
                    state->count = 0;
                }
                {
                    u32 selector;
                    if (state->flags & 0x80) {
                        selector = 1;
                    } else if (state->flags & 0x40) {
                        selector = 2;
                    } else if (state->flags & 0x10) {
                        selector = 3;
                    } else {
                        selector = 0;
                    }
                    battle_effect_draw_quad(variant, payload, state->count, 0, state->frame, selector,
                                ((f32)(u32)state->alpha / lbl_80348680) + lbl_80348648);
                }
            }
        }
    } break;
    case 0xf9:
    case 0xfa:
        battle_mld_file_id_release((s32)state->resource);
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }

    state->current++;
    battle_command_task_abort_check(&state->pad_20, &task->state);
}

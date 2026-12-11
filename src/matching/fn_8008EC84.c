typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct BattleFadeAndHoldTaskTask BattleFadeAndHoldTaskTask;
typedef struct BattleFadeAndHoldTaskWork BattleFadeAndHoldTaskWork;
typedef struct BattleFadeAndHoldTaskOwner BattleFadeAndHoldTaskOwner;
typedef struct BattleFadeAndHoldTaskIntermediate BattleFadeAndHoldTaskIntermediate;
typedef struct BattleFadeAndHoldTaskState BattleFadeAndHoldTaskState;
typedef struct BattleFadeAndHoldTaskResource BattleFadeAndHoldTaskResource;

struct BattleFadeAndHoldTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleFadeAndHoldTaskWork *work_24;
};

struct BattleFadeAndHoldTaskWork {
    BattleFadeAndHoldTaskOwner *owner_00;
    BattleFadeAndHoldTaskResource *resource_04;
    u8 pad_08[0x18];
    s16 frame_20;
    void *handle_24;
};

struct BattleFadeAndHoldTaskOwner {
    u8 pad_00[0x24];
    BattleFadeAndHoldTaskIntermediate *state_24;
};

struct BattleFadeAndHoldTaskIntermediate {
    u8 pad_000[0x2C];
    void *field_2C;
    u8 pad_030[0x1C];
    BattleFadeAndHoldTaskState *state_4C;
};

struct BattleFadeAndHoldTaskState {
    u8 pad_000[0xEC];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_0F4[0x70];
    f32 progress_164;
    u8 pad_168[0x94];
    void *handle_1FC;
};

struct BattleFadeAndHoldTaskResource {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    s16 value_14;
    s16 value_16;
    s16 value_18;
    s16 value_1A;
    s16 value_1C;
    s16 value_1E;
    s16 value_20;
};

extern void *battle_character_resolve_partner(void *object);
extern void battle_character_last_node_position(void *object, void *out);
extern void battle_vector_copy(void *input, void *out);
extern void *arena_allocate_tracked(s32 size);
extern void render_matrix_set_identity(void *object);
extern void render_matrix_translate(void *object, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_y(void *object, void *arg);
extern void arena_free_list0_clone(void *object);

void battle_fade_and_hold_task(BattleFadeAndHoldTaskTask *task) {
    BattleFadeAndHoldTaskIntermediate *intermediate;
    BattleFadeAndHoldTaskWork *work;
    BattleFadeAndHoldTaskOwner *owner;
    BattleFadeAndHoldTaskResource *resource;
    BattleFadeAndHoldTaskState *state;
    void *result;

    work = task->work_24;
    resource = work->resource_04;
    owner = work->owner_00;
    intermediate = owner->state_24;
    state = intermediate->state_4C;
    result = battle_character_resolve_partner(owner);

    work->frame_20++;
    switch (task->state_19) {
    case 0:
        battle_vector_copy(&intermediate->pad_000[0x1C], &work->pad_08[0]);
        battle_character_last_node_position(result, &work->pad_08[0x0C]);
        work->frame_20 = 0;
        state->flags_F0 |= 0x80000000;
        state->flags_EC |= 0x200;
        if (resource->value_10 == 0) {
            task->state_19 = 4;
        } else {
            task->state_19 = 1;
        }
        work->handle_24 = arena_allocate_tracked(0x40);

    case 1:
        if (work->frame_20 >= resource->value_10) {
            task->state_19 = 2;
        }
        break;

    case 2: {
        f32 step = 1.0f / (f32)(resource->value_12 - resource->value_10);
        state->progress_164 -= step;
        if (state->progress_164 <= -1.0f) {
            state->progress_164 = -1.0f;
            render_matrix_set_identity(work->handle_24);
            state->flags_F0 |= 0x40000000U;
            render_matrix_translate(work->handle_24, *(f32 *)&work->pad_08[0x0C],
                        *(f32 *)&work->pad_08[0x10], *(f32 *)&work->pad_08[0x14]);
            render_matrix_rotate_y(work->handle_24, intermediate->field_2C);
            state->handle_1FC = work->handle_24;
            if (work->frame_20 < resource->value_14) {
                task->state_19 = 3;
            } else {
                task->state_19 = 4;
            }
        }
    } break;

    case 3:
        if (work->frame_20 >= resource->value_14) {
            task->state_19 = 4;
        }
        break;

    case 4: {
        f32 step = 1.0f / (f32)(resource->value_16 - resource->value_12);
        state->progress_164 += step;
        if (state->progress_164 >= 0.0f) {
            state->progress_164 = 0.0f;
            if (work->frame_20 < resource->value_18) {
                task->state_19 = 5;
            } else {
                task->state_19 = 7;
            }
        }
    } break;

    case 5:
        if (work->frame_20 >= resource->value_18) {
            if (work->frame_20 >= resource->value_1A - 1) {
                task->state_19 = 7;
            } else {
                task->state_19 = 6;
            }
        }
        break;

    case 6:
        if (work->frame_20 >= resource->value_1A - 1) {
            task->state_19 = 7;
        }
        break;

    case 7: {
        f32 step = 1.0f / (f32)(resource->value_1C - resource->value_1A);
        state->progress_164 -= step;
        if (state->progress_164 <= -1.0f) {
            state->progress_164 = -1.0f;
            state->handle_1FC = 0;
            state->flags_F0 &= 0xBFFFFFFF;
            if (work->frame_20 >= resource->value_1E - 1) {
                task->state_19 = 9;
            } else {
                task->state_19 = 8;
            }
        }
    } break;

    case 8:
        if (work->frame_20 >= resource->value_1E - 1) {
            task->state_19 = 9;
        }
        break;

    case 9: {
        f32 step = 1.0f / (f32)(resource->value_20 - resource->value_1E);
        state->progress_164 += step;
        if (state->progress_164 >= 0.0f) {
            state->progress_164 = 0.0f;
            task->state_19 = 10;
        }
    } break;

    case 10:
        state->progress_164 = 0.0f;
        state->flags_F0 &= 0x7FFFFFFFU;
        state->flags_EC &= 0xFFFFFDFF;
        if (work->handle_24 != 0) {
            arena_free_list0_clone(work->handle_24);
            work->handle_24 = 0;
        }
        task->state_19 = 11;
        break;

    case 11:
        task->flags_18 |= 0x40;
        break;
    }
}

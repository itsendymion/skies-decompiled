typedef signed char s8;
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

typedef struct BattleCameraTargetTaskState {
    s8 mode_00;
    s8 previous_mode_01;
    s16 selected_02;
    u8 pad_04[4];
    f32 height_08;
    f32 distance_0C;
    u8 pad_10[0x1E];
    u8 index_2E;
    u8 pad_2F;
    s16 substate_30;
} BattleCameraTargetTaskState;

typedef struct BattleCameraTargetTaskInner {
    u8 pad_00[0x20];
    Vec3f current_20;
    Vec3f context_2C;
    Vec3f previous_38;
    u8 pad_44[0x24];
    u32 flags_68;
    BattleCameraTargetTaskState *state_6C;
} BattleCameraTargetTaskInner;

typedef struct BattleCameraTargetTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 lifecycle_19;
    u8 pad_1A[0xA];
    BattleCameraTargetTaskInner *inner_24;
} BattleCameraTargetTaskObject;

typedef struct BattleCameraTargetTaskActorData {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x70];
    f32 value_164;
    u8 pad_168[0x84];
    u32 flags_1EC;
} BattleCameraTargetTaskActorData;

typedef struct BattleCameraTargetTaskActorBody {
    u8 pad_00[0x4C];
    BattleCameraTargetTaskActorData *data_4C;
} BattleCameraTargetTaskActorBody;

typedef struct BattleCameraTargetTaskActor {
    u8 pad_00[0x24];
    BattleCameraTargetTaskActorBody *body_24;
} BattleCameraTargetTaskActor;

typedef struct BattleCameraTargetTaskActorLoop {
    s8 index;
    BattleCameraTargetTaskActor **position;
} BattleCameraTargetTaskActorLoop;

typedef struct BattleCameraTargetTaskGlobal {
    u8 pad_000[0x40];
    void *primary_040;
    void *secondary_044;
    u32 flags_048;
    Vec3f current_04C;
    Vec3f previous_058;
    u32 context_064[3];
    u8 pad_070[0x50];
    Vec3f target_0C0;
    u8 pad_0CC[0x44];
    f32 distance_110;
    u8 pad_114[0x4C];
    f32 height_160;
    u8 pad_164[0x36];
    s16 mode_19A;
} BattleCameraTargetTaskGlobal;

typedef struct BattleCameraTargetTaskFlagRecord {
    u8 pad_00[0x20];
    u32 flags_20;
} BattleCameraTargetTaskFlagRecord;

extern BattleCameraTargetTaskGlobal battle_camera_globals;
extern BattleCameraTargetTaskActor *battle_character_tasks[14];
extern BattleCameraTargetTaskFlagRecord pad_inputs[4];
extern void *battle_debug_root;
extern u32 current_battle_phase;
extern s32 battle_mode_state;
extern const f32 lbl_803481B8;
extern const f32 lbl_80348210;

extern void battle_mode_history_and_colours(s8 mode, s8 update);
extern void battle_camera_setup_sequence_step(BattleCameraTargetTaskObject *object);
extern void battle_camera_overview(BattleCameraTargetTaskObject *object);
extern void battle_camera_idle_drift(BattleCameraTargetTaskObject *object);
extern void battle_camera_target_mode(BattleCameraTargetTaskObject *object);
extern void battle_camera_select_behaviour(BattleCameraTargetTaskObject *object);
extern void battle_camera_overview_mode(BattleCameraTargetTaskObject *object);
extern void battle_characters_bounding_square(Vec3f *vector, f32 *first, f32 *second, int mode);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_random_camera_angle(f32 *value);
extern void vector_z_rotate_by_mode(Vec3f *value, s8 mode, f32 x, f32 z, f32 y);
extern void direction_angles_from_a_to_b(Vec3f *context, Vec3f *previous, Vec3f *current);
extern void battle_camera_install_body(int index, void *payload);
extern void battle_camera_fade_characters_near_eye(int arg0, int arg1, int arg2);
extern void battle_status_window_reset_forward(void);
extern void battle_vector_copy_words(u32 *source, u32 *destination);
extern void battle_slots_refresh_unless_suppressed(void);
extern int battle_mld_all_released(void);
extern u8 battle_character_pick_random_by_class(int value);
extern void battle_resources_finish_cleanup(void);
extern void battle_party_start_turn_poses(u8 index);
extern void arena_free_list0_clone(BattleCameraTargetTaskState *state);

void battle_camera_target_task(BattleCameraTargetTaskObject *object)
{
    BattleCameraTargetTaskActorLoop actors;
    BattleCameraTargetTaskInner *inner = object->inner_24;
    BattleCameraTargetTaskState *state = inner->state_6C;

    switch (object->lifecycle_19) {
    case 0: {
        s8 i;
        object->lifecycle_19 = 1;
        for (i = 0; i < 4; i++) {
            pad_inputs[i].flags_20 &= 0x7FFFFFFFU;
            if (i == 2) {
                pad_inputs[i].flags_20 |= 0x80000000U;
            }
        }
        break;
    }
    case 1: {
        s8 requested;

        if (battle_camera_globals.flags_048 & 0x10000000U) {
            state->mode_00 = 11;
            battle_camera_globals.flags_048 &= 0xEFFFFFFFU;
            battle_camera_globals.flags_048 |= 0x08000000U;
        } else {
            if (battle_debug_root != 0) {
                requested = -1;
            } else {
                switch (current_battle_phase) {
                case 1: requested = 1; break;
                case 4: requested = 2; break;
                case 7: requested = 5; break;
                case 8: requested = 4; break;
                case 5: requested = 7; break;
                case 3: requested = 8; break;
                case 6: requested = 9; break;
                default: requested = -1; break;
                }
            }
            state->mode_00 = requested;
        }

        if (battle_camera_globals.flags_048 & 0x20000000U) {
            state->mode_00 = 10;
        }

        if (state->previous_mode_01 != state->mode_00) {
            battle_mode_history_and_colours(state->mode_00, 1);
            state->previous_mode_01 = state->mode_00;
            state->substate_30 = 0;
        }

        switch (state->mode_00) {
        case 11:
            battle_camera_setup_sequence_step(object);
            break;
        case 10:
            {
            Vec3f *working;
            Vec3f *previous_again;
            BattleCameraTargetTaskInner *case_inner;
            case_inner = object->inner_24;
            state = case_inner->state_6C;
            switch (state->substate_30) {
            case 0: {
                Vec3f vector;
                f32 second;
                f32 first;
                f32 height;
                working = &case_inner->previous_38;
                battle_characters_bounding_square(&vector, &first, &second, 0);
                if (first > second) {
                    state->distance_0C = first;
                } else {
                    state->distance_0C = second;
                }
                state->distance_0C = lbl_80348210 * state->distance_0C;
                vector.y = lbl_803481B8;
                battle_vector_copy(&vector, working);
                battle_random_camera_angle(&state->height_08);
                height = state->distance_0C;
                {
                    working = &case_inner->current_20;
                    previous_again = &case_inner->previous_38;
                    vector_z_rotate_by_mode(working, 0, lbl_803481B8,
                                state->height_08, height);
                    working->x += previous_again->x;
                    working->z += previous_again->z;
                    working->y = height;
                    direction_angles_from_a_to_b(&case_inner->context_2C, previous_again,
                                working);
                }
                battle_camera_install_body(2, 0);
                state->substate_30 = 1;
                break;
            }
            case 1:
                battle_camera_fade_characters_near_eye(-1, -1, 0);
                break;
            }
            {
                f32 saved_distance = state->distance_0C;
                f32 saved_height = state->height_08;
                BattleCameraTargetTaskGlobal *globals = &battle_camera_globals;
                globals->mode_19A = 11;
                globals->distance_110 = saved_distance;
                battle_vector_copy(&case_inner->previous_38, &globals->target_0C0);
                globals->height_160 = saved_height;
            }
            }
            break;
        case 1:
            battle_camera_target_mode(object);
            break;
        case 8:
            state->selected_02 = -1;
            battle_status_window_reset_forward();
            battle_camera_overview(object);
            {
                actors.index = 0;
                actors.position = &battle_character_tasks[actors.index];
                for (; actors.index < 14;
                     actors.position++, actors.index++) {
                    BattleCameraTargetTaskActor *actor = *actors.position;
                    if (actor != 0) {
                        BattleCameraTargetTaskActorData *data = actor->body_24->data_4C;
                        if (!(data->flags_F0 & 0x80000000U)) {
                            data->value_164 = lbl_803481B8;
                            data->flags_1EC |= 0x20000000U;
                        }
                    }
                }
            }
            battle_camera_fade_characters_near_eye(-1, -1, 0);
            break;
        case 7:
            if (!(battle_camera_globals.flags_048 & 0x08000000U)) {
                battle_vector_copy(&battle_camera_globals.current_04C, &inner->current_20);
                battle_vector_copy(&battle_camera_globals.previous_058, &inner->previous_38);
                battle_vector_copy_words(battle_camera_globals.context_064, (u32 *)&inner->context_2C);
            }
            {
                actors.index = 0;
                actors.position = &battle_character_tasks[actors.index];
                for (; actors.index < 14;
                     actors.position++, actors.index++) {
                    BattleCameraTargetTaskActor *actor = *actors.position;
                    if (actor != 0) {
                        BattleCameraTargetTaskActorData *data = actor->body_24->data_4C;
                        if (!(data->flags_F0 & 0x80000000U)) {
                            data->value_164 = lbl_803481B8;
                            data->flags_1EC |= 0x20000000U;
                        }
                    }
                }
            }
            battle_camera_fade_characters_near_eye(-1, -1, 1);
            battle_slots_refresh_unless_suppressed();
            break;
        case 2:
            battle_camera_select_behaviour(object);
            if (battle_camera_globals.primary_040 == 0) {
                battle_camera_fade_characters_near_eye(-1, -1, 0);
            }
            break;
        case 5:
            battle_status_window_reset_forward();
            state = object->inner_24->state_6C;
            switch (state->substate_30) {
            case 0:
                if (battle_mld_all_released() == 0) {
                    break;
                }
                state->substate_30 = 1;
                /* fall through */
            case 1:
                state->index_2E = battle_character_pick_random_by_class(1);
                battle_resources_finish_cleanup();
                battle_party_start_turn_poses(state->index_2E);
                state->substate_30 = 2;
                {
                    actors.index = 0;
                    actors.position = &battle_character_tasks[actors.index];
                    for (; actors.index < 14;
                         actors.position++, actors.index++) {
                        BattleCameraTargetTaskActor *actor = *actors.position;
                        if (actor != 0) {
                            BattleCameraTargetTaskActorData *data = actor->body_24->data_4C;
                            data->value_164 = lbl_803481B8;
                            data->flags_1EC |= 0x20000000U;
                        }
                    }
                }
                /* fall through */
            case 2:
                battle_camera_fade_characters_near_eye(state->index_2E, -1, 1);
                break;
            }
            battle_vector_copy(&battle_camera_globals.current_04C, &inner->current_20);
            battle_vector_copy(&battle_camera_globals.previous_058, &inner->previous_38);
            battle_vector_copy_words(battle_camera_globals.context_064, (u32 *)&inner->context_2C);
            break;
        case 4:
            state = object->inner_24->state_6C;
            switch (state->substate_30) {
            case 0:
                battle_status_window_reset_forward();
                state->substate_30 = 1;
                /* fall through */
            case 1:
                break;
            }
            battle_camera_fade_characters_near_eye(-1, -1, 0);
            break;
        case 9:
            battle_camera_overview_mode(object);
            break;
        default:
            switch (battle_mode_state) {
            case 5:
                battle_vector_copy(&battle_camera_globals.current_04C, &inner->current_20);
                battle_vector_copy(&battle_camera_globals.previous_058, &inner->previous_38);
                battle_vector_copy_words(battle_camera_globals.context_064, (u32 *)&inner->context_2C);
                battle_camera_fade_characters_near_eye(-1, -1, 0);
                battle_status_window_reset_forward();
                break;
            default:
                battle_camera_idle_drift(object);
                break;
            }
            break;
        }

        if (inner->flags_68 & 0x20000000U) {
            object->lifecycle_19 = 2;
        }
        break;
    }
    case 2:
        arena_free_list0_clone(state);
        object->flags_18 |= 0x40;
        break;
    }
}

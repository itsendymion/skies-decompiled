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

typedef struct BattleCameraOverviewModeState {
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
} BattleCameraOverviewModeState;

typedef struct BattleCameraOverviewModeInner {
    u8 pad_00[0x20];
    Vec3f current_20;
    Vec3f context_2C;
    Vec3f previous_38;
    u8 pad_44[0x24];
    u32 flags_68;
    BattleCameraOverviewModeState *state_6C;
} BattleCameraOverviewModeInner;

typedef struct BattleCameraOverviewModeObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 lifecycle_19;
    u8 pad_1A[0xA];
    BattleCameraOverviewModeInner *inner_24;
} BattleCameraOverviewModeObject;

typedef struct BattleCameraOverviewModeActorData {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x70];
    f32 value_164;
    u8 pad_168[0x84];
    u32 flags_1EC;
} BattleCameraOverviewModeActorData;

typedef struct BattleCameraOverviewModeActorBody {
    u8 pad_00[0x4C];
    BattleCameraOverviewModeActorData *data_4C;
} BattleCameraOverviewModeActorBody;

typedef struct BattleCameraOverviewModeActor {
    u8 pad_00[0x24];
    BattleCameraOverviewModeActorBody *body_24;
} BattleCameraOverviewModeActor;

typedef struct BattleCameraOverviewModeActorLoop {
    s8 index;
    BattleCameraOverviewModeActor **position;
} BattleCameraOverviewModeActorLoop;

typedef struct BattleCameraOverviewModeGlobal {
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
} BattleCameraOverviewModeGlobal;


extern BattleCameraOverviewModeGlobal battle_camera_globals;
extern BattleCameraOverviewModeActor *battle_character_tasks[14];
extern struct { u8 reserved[0x6C]; u32 flags; } battle_state;
extern const f32 lbl_803481B8, lbl_80348210, lbl_803481C8;
extern void battle_characters_bounding_square(Vec3f *, f32 *, f32 *, int);
extern void battle_vector_copy(Vec3f *, Vec3f *);
extern void battle_random_camera_angle(f32 *);
extern void vector_z_rotate_by_mode(Vec3f *, s8, f32, f32, f32);
extern void direction_angles_from_a_to_b(Vec3f *, Vec3f *, Vec3f *);
extern void battle_camera_install_body(int, void *);
extern void battle_camera_fade_characters_near_eye(int, int, int);
extern void battle_actor_mask_set_low(void), battle_status_window_reset_forward(void), battle_members_copy_colours(void);
extern int battle_slots_any_masked_state_set(int), battle_slots_any_state_above_reference(int);
extern void battle_stv_start_next_load(void), battle_actor_mask_clear_low(void), battle_opening_status_task(void);
extern BattleCameraOverviewModeObject *battle_task_node_create_counted(void (*)(void));
extern void arena_allocate_filled(void *, int, int);
static inline int RestoreCameraHeight(f32 distance, Vec3f *position, f32 *height) {
    switch (battle_camera_globals.mode_19A) {
    case 10: case 11:
        if (battle_camera_globals.distance_110 == distance &&
            battle_camera_globals.target_0C0.x == position->x &&
            battle_camera_globals.target_0C0.y == position->y &&
            battle_camera_globals.target_0C0.z == position->z) {
            *height = battle_camera_globals.height_160;
            return 1;
        }
        break;
    }
    return 0;
}
void battle_camera_overview_mode(BattleCameraOverviewModeObject *object) {
    BattleCameraOverviewModeInner *inner = object->inner_24;
    BattleCameraOverviewModeState *state = inner->state_6C;
    BattleCameraOverviewModeActorLoop actors;
    switch (state->substate_30) {
    case 0: {
        Vec3f vector;
        f32 second, first;
        if (battle_state.flags & 0x20000) return;
        battle_camera_install_body(2, 0);
        battle_characters_bounding_square(&vector, &first, &second, 0);
        if (first > second) state->distance_0C = first;
        else state->distance_0C = second;
        state->distance_0C = lbl_80348210 * state->distance_0C;
        vector.y = lbl_803481B8;
        battle_vector_copy(&vector, &inner->previous_38);
        if (!RestoreCameraHeight(state->distance_0C, &inner->previous_38, &state->height_08))
            battle_random_camera_angle(&state->height_08);
        state->substate_30 = 1;
        break;
    }
    case 1:
        battle_actor_mask_set_low(); battle_status_window_reset_forward();
        if (battle_slots_any_masked_state_set(2) || battle_slots_any_state_above_reference(2)) state->substate_30 = 4;
        else { battle_members_copy_colours(); state->substate_30 = 6; }
        break;
    case 2:
        actors.index = 0;
        actors.position = &battle_character_tasks[actors.index];
        for (; actors.index < 14; actors.position++, actors.index++) {
            if (*actors.position) {
                BattleCameraOverviewModeActorData *data = (*actors.position)->body_24->data_4C;
                if (!(data->flags_F0 & 0x80000000)) {
                    data->value_164 = lbl_803481B8;
                    data->flags_1EC |= 0x20000000U;
                }
            }
        }
        break;
    case 3: battle_camera_fade_characters_near_eye(-1, -1, 0); break;
    case 4:
        if (!(battle_state.flags & 0x80000000)) {
            if (battle_state.flags & 0x200) return;
            battle_stv_start_next_load(); state->substate_30 = 5;
        }
        break;
    case 5:
        if (!(battle_state.flags & 0x80000000)) {
            BattleCameraOverviewModeObject *task = battle_task_node_create_counted(battle_opening_status_task);
            arena_allocate_filled(&task->inner_24, 8, 0);
            state->substate_30 = 2;
        }
        break;
    case 6:
        if (!(battle_state.flags & 0x80000000)) {
            battle_stv_start_next_load(); state->substate_30 = 7;
        }
        break;
    case 7:
        if (!(battle_state.flags & 0x80000000)) {
            battle_actor_mask_clear_low(); state->substate_30 = 3;
        }
        break;
    }
    actors.index = 0;
        actors.position = &battle_character_tasks[actors.index];
        for (; actors.index < 14; actors.position++, actors.index++) {
        if (*actors.position) {
            BattleCameraOverviewModeActorData *data = (*actors.position)->body_24->data_4C;
            data->value_164 = lbl_803481B8;
            data->flags_1EC |= 0x20000000U;
        }
    }
    switch (state->substate_30) {
    case 3: case 6: case 7: break;
    default: {
        f32 distance = state->distance_0C;
        f32 height = state->height_08;
        battle_camera_globals.mode_19A = 11;
        battle_camera_globals.distance_110 = distance;
        battle_vector_copy(&inner->previous_38, &battle_camera_globals.target_0C0);
        battle_camera_globals.height_160 = height;
        distance = state->distance_0C;
        vector_z_rotate_by_mode(&inner->current_20, 0, lbl_803481B8, state->height_08, distance);
        inner->current_20.x += inner->previous_38.x;
        inner->current_20.z += inner->previous_38.z;
        inner->current_20.y = distance;
        direction_angles_from_a_to_b(&inner->context_2C, &inner->previous_38, &inner->current_20);
        state->height_08 += lbl_803481C8;
        break;
    }
    }
}

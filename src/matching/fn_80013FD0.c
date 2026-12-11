typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraIdleDriftState {
    char pad_00[8];
    f32 value_08;
    f32 step_0c;
    char pad_10[0x1c];
    s16 count_2c;
    char pad_2e[2];
    s16 mode_30;
    u32 flags_34;
} BattleCameraIdleDriftState;

typedef struct BattleCameraIdleDriftInner {
    char pad_00[0x20];
    Vec3f vector_20;
    u32 context_2c[3];
    Vec3f vector_38;
    char pad_44[0x28];
    BattleCameraIdleDriftState *state_6c;
} BattleCameraIdleDriftInner;

typedef struct BattleCameraIdleDriftObject {
    char pad_00[0x24];
    BattleCameraIdleDriftInner *inner_24;
} BattleCameraIdleDriftObject;

typedef struct BattleCameraIdleDriftGlobals {
    char pad_00[0x48];
    u32 flags_48;
} BattleCameraIdleDriftGlobals;

typedef struct BattleCameraIdleDriftMode {
    u16 value_00;
    char tail[0x10];
} BattleCameraIdleDriftMode;

typedef struct BattleCameraIdleDriftGlobalState {
    char pad_00[0x190];
    void *field_190;
} BattleCameraIdleDriftGlobalState;

extern BattleCameraIdleDriftGlobals battle_camera_globals;
extern BattleCameraIdleDriftGlobalState battle_state;
extern BattleCameraIdleDriftMode battle_stage_state;
extern const f32 lbl_803481B8;
extern const f32 lbl_803481C4;
extern const f32 lbl_803481C8;
extern const f64 lbl_803481E8;
extern const f32 lbl_80348204;
extern const f32 lbl_80348208;
extern const f32 lbl_8034820C;
extern const f32 lbl_80348230;
extern const f32 lbl_80348234;

extern int game_rand(void);
extern void vector_z_rotate_by_mode(Vec3f *value, int mode, f32 x, f32 z, f32 y);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void battle_status_window_reset_forward(void);
extern void battle_vector_copy_words(u32 *source, u32 *destination);
extern void *memset(void *dst, int value, unsigned int size);

void battle_camera_idle_drift(BattleCameraIdleDriftObject *object) {
    BattleCameraIdleDriftInner *inner = object->inner_24;
    BattleCameraIdleDriftState *state = inner->state_6c;

    if (state->mode_30 != 0) {
        if ((battle_camera_globals.flags_48 & 0x80000000U) != 0) {
            battle_camera_globals.flags_48 &= ~0x80000000U;
            state->mode_30 = 6;
        }
        if ((battle_camera_globals.flags_48 & 0x40000000U) != 0) {
            state->mode_30 = 7;
        }
    }

    switch (state->mode_30) {
    case 0:
        switch (battle_stage_state.value_00) {
        default:
            if ((game_rand() % 2) != 0) {
                state->mode_30 = 1;
            } else {
                state->mode_30 = 3;
            }
            break;
        case 1:
        case 3:
            state->mode_30 = 1;
            break;
        case 2:
            state->mode_30 = 3;
            break;
        }

        if (battle_state.field_190 != 0) {
            state->step_0c = lbl_80348234;
        } else {
            state->step_0c = lbl_803481C8;
        }
        break;

    case 1:
        vector_z_rotate_by_mode(&inner->vector_20, 0, lbl_80348204,
                    state->value_08, lbl_80348208);
        inner->vector_20.y = lbl_8034820C;
        inner->vector_38.x = lbl_803481B8;
        inner->vector_38.y = lbl_80348230 + inner->vector_20.y;
        inner->vector_38.z = lbl_803481B8;
        state->mode_30 = 2;
        state->flags_34 = 0;
        if ((game_rand() % 2) != 0) {
            state->flags_34 |= 1;
        }
        break;

    case 2:
        if ((state->flags_34 & 1) != 0) {
            state->value_08 = lbl_803481C4 * state->step_0c +
                              state->value_08;
        } else {
            state->value_08 -= lbl_803481C4 * state->step_0c;
        }
        vector_z_rotate_by_mode(&inner->vector_20, 0, lbl_80348204,
                    state->value_08, lbl_80348208);
        inner->vector_20.y = lbl_8034820C;
        inner->vector_38.y -= state->step_0c;
        if (inner->vector_38.y < 0.0f) {
            inner->vector_38.y = 0.0f;
        }
        break;

    case 3: {
        state->count_2c = 0;
        vector_z_rotate_by_mode(&inner->vector_20, 0, lbl_80348204,
                    state->value_08, (f32)state->count_2c);
        inner->vector_20.y = lbl_8034820C;
        memset(&inner->vector_38, 0, 0xc);
        state->mode_30 = 4;
        state->flags_34 = 0;
        if ((game_rand() % 2) != 0) {
            state->flags_34 |= 1;
        }
        break;
    }

    case 4: {
        if ((state->flags_34 & 1) != 0) {
            state->value_08 = lbl_803481C4 * state->step_0c +
                              state->value_08;
        } else {
            state->value_08 -= lbl_803481C4 * state->step_0c;
        }
        vector_z_rotate_by_mode(&inner->vector_20, 0, lbl_80348204,
                    state->value_08,
                    (f32)state->count_2c * state->step_0c);
        inner->vector_20.y = lbl_8034820C;
        state->count_2c = state->count_2c + 1;
        if ((f32)state->count_2c * state->step_0c > lbl_80348208) {
            state->count_2c = state->count_2c - 1;
        }
        break;
    }

    case 7:
        battle_vector_copy((Vec3f *)((char *)&battle_camera_globals + 0x4c),
                    &inner->vector_20);
        battle_vector_copy((Vec3f *)((char *)&battle_camera_globals + 0x58),
                    &inner->vector_38);
        battle_vector_copy_words((u32 *)((char *)&battle_camera_globals + 0x64),
                    inner->context_2c);
        break;
    }

    direction_angles_from_a_to_b(inner->context_2c, &inner->vector_38,
                &inner->vector_20);
    battle_status_window_reset_forward();
}

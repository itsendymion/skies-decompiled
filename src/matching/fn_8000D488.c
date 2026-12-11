typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3AdvanceWithEndpointModeRecord {
    u8 pad_00[0x08];
    s32 mode_08;
    Vec3f vector_0C;
    u8 pad_18[0x04];
    Vec3f vector_1C;
    Vec3f vector_28;
    s16 transition_34;
} Vec3AdvanceWithEndpointModeRecord;

__declspec(section ".sdata2") extern const f32 lbl_80348138;

extern void battle_vector_copy(Vec3f *src, Vec3f *dst);

void vec3_advance_with_endpoint_mode(Vec3AdvanceWithEndpointModeRecord *state, Vec3f *value)
{
    s16 index;
    index = 0;

    value->x += state->vector_1C.x;
    value->y += state->vector_1C.y;
    value->z += state->vector_1C.z;

    if (state->vector_1C.x != 0.0f) {
        index = 0;
    } else if (state->vector_1C.y != 0.0f) {
        index = 1;
    } else if (state->vector_1C.z != 0.0f) {
        index = 2;
    }

    switch (state->mode_08) {
    case 0:
        if ((&state->vector_1C.x)[index] >= 0.0f) {
            if ((&value->x)[index] >= (&state->vector_0C.x)[index]) {
                battle_vector_copy(&state->vector_28, value);
            }
        } else if ((&value->x)[index] <= (&state->vector_0C.x)[index]) {
            battle_vector_copy(&state->vector_28, value);
        }
        break;
    case 1:
        if ((&state->vector_1C.x)[index] >= 0.0f) {
            if ((&value->x)[index] >= (&state->vector_28.x)[index]) {
                battle_vector_copy(&state->vector_0C, value);
            }
        } else if ((&value->x)[index] <= (&state->vector_28.x)[index]) {
            battle_vector_copy(&state->vector_0C, value);
        }
        break;
    case 2:
        {
        s32 changed = 0;

        if (state->transition_34 == 0) {
            if ((&state->vector_1C.x)[index] >= 0.0f) {
                if ((&value->x)[index] >= (&state->vector_0C.x)[index]) {
                    battle_vector_copy(&state->vector_0C, value);
                    state->transition_34 = 1;
                    changed = 1;
                }
            } else if ((&value->x)[index] <= (&state->vector_0C.x)[index]) {
                battle_vector_copy(&state->vector_0C, value);
                state->transition_34 = 1;
                changed = 1;
            }
        } else if ((&state->vector_1C.x)[index] >= 0.0f) {
            if ((&value->x)[index] >= (&state->vector_28.x)[index]) {
                battle_vector_copy(&state->vector_28, value);
                state->transition_34 = 0;
                changed = 1;
            }
        } else if ((&value->x)[index] <= (&state->vector_28.x)[index]) {
            battle_vector_copy(&state->vector_28, value);
            state->transition_34 = 0;
            changed = 1;
        }

        if (changed == 1) {
            state->vector_1C.x = lbl_80348138 * state->vector_1C.x;
            state->vector_1C.y = lbl_80348138 * state->vector_1C.y;
            state->vector_1C.z = lbl_80348138 * state->vector_1C.z;
        }
        }
        break;
    }
}

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScriptCameraPathAdvanceVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptCameraPathAdvanceVector;

typedef struct ScriptCameraPathAdvancePair {
    ScriptCameraPathAdvanceVector *vectors[2];
} ScriptCameraPathAdvancePair;

typedef struct ScriptCameraPathAdvanceState {
    u32 count;
    u32 index;
    s32 *times;
    ScriptCameraPathAdvanceVector **first;
    ScriptCameraPathAdvancePair *second;
    ScriptCameraPathAdvanceVector **third;
    ScriptCameraPathAdvancePair *fourth;
    f32 *angles;
} ScriptCameraPathAdvanceState;

typedef struct ScriptCameraPathAdvanceGlobal {
    u8 pad_0000[0x18FC];
    ScriptCameraPathAdvanceVector vector_18FC;
    s32 angles_1908[3];
    ScriptCameraPathAdvanceState *state_1914;
    s32 time_1918;
} ScriptCameraPathAdvanceGlobal;

extern ScriptCameraPathAdvanceGlobal field_script_state;
extern const f32 lbl_8034C188;

extern void bezier_cubic_evaluate(f32 first, f32 second,
                        ScriptCameraPathAdvanceVector *a,
                        ScriptCameraPathAdvanceVector *b,
                        ScriptCameraPathAdvanceVector *c,
                        ScriptCameraPathAdvanceVector *d,
                        ScriptCameraPathAdvanceVector *out);
extern void points_to_rotation(ScriptCameraPathAdvanceVector *first,
                        ScriptCameraPathAdvanceVector *second,
                        s32 *out);

#pragma fp_contract on
void script_camera_path_advance(void)
{
    ScriptCameraPathAdvanceGlobal *global;
    ScriptCameraPathAdvanceState *state;
    ScriptCameraPathAdvanceVector local;

    global = &field_script_state;
    state = global->state_1914;
    if (state == 0) {
        return;
    }

    if (global->time_1918 == state->times[state->index]) {
        global->time_1918 = 0;
        state->index++;
        if (state->index >= state->count - 2) {
            state->index = 1;
        }
    }

    bezier_cubic_evaluate((f32)global->time_1918,
                (f32)state->times[state->index],
                state->first[state->index],
                state->second[state->index].vectors[0],
                state->second[state->index].vectors[1],
                state->first[state->index + 1],
                &field_script_state.vector_18FC);
    bezier_cubic_evaluate((f32)global->time_1918,
                (f32)state->times[state->index],
                state->third[state->index],
                state->fourth[state->index].vectors[0],
                state->fourth[state->index].vectors[1],
                state->third[state->index + 1],
                &local);
    points_to_rotation(&local, &field_script_state.vector_18FC,
                field_script_state.angles_1908);

    field_script_state.angles_1908[2] =
        (s32)(lbl_8034C188 *
              (state->angles[state->index] +
               (((f32)global->time_1918 - 0.0f) /
                ((f32)state->times[state->index] - 0.0f) *
                (state->angles[state->index + 1] -
                 state->angles[state->index]))));
    global->time_1918++;
}
#pragma fp_contract reset

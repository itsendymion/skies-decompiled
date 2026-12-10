typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801F773CVector {
    f32 x;
    f32 y;
    f32 z;
} Fn801F773CVector;

typedef struct Fn801F773CPair {
    Fn801F773CVector *vectors[2];
} Fn801F773CPair;

typedef struct Fn801F773CState {
    u32 count;
    u32 index;
    s32 *times;
    Fn801F773CVector **first;
    Fn801F773CPair *second;
    Fn801F773CVector **third;
    Fn801F773CPair *fourth;
    f32 *angles;
} Fn801F773CState;

typedef struct Fn801F773CGlobal {
    u8 pad_0000[0x18FC];
    Fn801F773CVector vector_18FC;
    s32 angles_1908[3];
    Fn801F773CState *state_1914;
    s32 time_1918;
} Fn801F773CGlobal;

extern Fn801F773CGlobal field_script_state;
extern const f32 lbl_8034C188;

extern void bezier_cubic_evaluate(f32 first, f32 second,
                        Fn801F773CVector *a,
                        Fn801F773CVector *b,
                        Fn801F773CVector *c,
                        Fn801F773CVector *d,
                        Fn801F773CVector *out);
extern void points_to_rotation(Fn801F773CVector *first,
                        Fn801F773CVector *second,
                        s32 *out);

#pragma fp_contract on
void script_camera_path_advance(void)
{
    Fn801F773CGlobal *global;
    Fn801F773CState *state;
    Fn801F773CVector local;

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

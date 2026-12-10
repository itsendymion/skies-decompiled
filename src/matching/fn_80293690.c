typedef float f32;
typedef signed short s16;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Values {
    Vec3 first;
    Vec3 second;
    s16 first_short;
    s16 second_short;
    int mode;
} Values;

extern void motion_sample_vector_halfword_record(Values *source, void *value, void **outputs, f32 scale);
extern void render_camera_look_through(Values *value);

/* The caller-owned input cannot overlap this call's fresh result and output
 * pointer array; state that non-overlap contract as in render_camera_look_through. */
void motion_sample_vectors_and_angles(Values *__restrict source, void *value, f32 scale)
{
    Values result;
    void *outputs[4];

    outputs[0] = &result.first;
    outputs[1] = &result.second;
    outputs[2] = &result.first_short;
    outputs[3] = &result.second_short;
    result.mode = source->mode;
    motion_sample_vector_halfword_record(source, value, outputs, scale);
    render_camera_look_through(&result);
}

#pragma fp_contract on
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ChunkEditWaveVerticesInput {
    u32 field_00;
    void *data_04;
} ChunkEditWaveVerticesInput;

typedef struct ChunkEditWaveVerticesDescriptor {
    s16 kind;
    s16 count;
    s16 field_04;
    u8 pad_06[2];
    f32 *values;
    ChunkEditWaveVerticesInput *owner;
} ChunkEditWaveVerticesDescriptor;

typedef struct ChunkEditWaveVerticesVec3 {
    f32 x;
    f32 y;
    f32 z;
} ChunkEditWaveVerticesVec3;

typedef struct ChunkEditWaveVerticesPayload {
    f32 field_00;
    f32 center_y_04;
    f32 center_z_08;
    f32 phase_0C;
    f32 scale_10;
    f32 *samples_14;
    f32 min_18;
    f32 max_1C;
    ChunkEditWaveVerticesVec3 *table_20;
    u8 pad_24;
    s8 mode_25;
    u8 pad_26[6];
    f32 speed_2C;
    f32 lower_30;
    f32 upper_34;
    f32 limit_x_38;
    f32 limit_z_3C;
} ChunkEditWaveVerticesPayload;

extern int chunk_edit_describe_vertex_chunk(const ChunkEditWaveVerticesInput *input,
                       ChunkEditWaveVerticesDescriptor *descriptor);
extern f32 angle_sine_16bit(s32 angle);
extern void fn_8024DA8C(void);

extern const f32 lbl_8034C73C;
extern const f32 lbl_8034C758;
extern const f32 lbl_8034C75C;
extern u8 vertex_chunk_stride_words[];

/*
 * Same-TU chunk_edit_test_vertex_bands, auto-inlined by retail: 1 when the sample lies in
 * [min, max] and the table point passes the height band and X/Z distance
 * limits. Body as the accepted chunk_edit_test_vertex_bands source; `u16 index` (instead of
 * `int index` + `(u16)` casts) also matches chunk_edit_test_vertex_bands standalone.
 */
static inline int vertex_valid(ChunkEditWaveVerticesPayload *object, u16 index, f32 value) {
    int result = 1;

    if (value < object->min_18 || value > object->max_1C) {
        result = 0;
    }
    if (object->table_20 != 0) {
        if (object->lower_30 != object->upper_34) {
            if (object->lower_30 > object->table_20[index].y ||
                object->upper_34 < object->table_20[index].y) {
                result = 0;
            }
        }
        if (object->limit_x_38 != object->limit_z_3C) {
            f32 difference = object->field_00 - object->table_20[index].x;
            if (difference < 0.0f) {
                difference = lbl_8034C73C * difference;
            }
            if (difference > object->limit_x_38) {
                result = 0;
            }
            difference = object->center_z_08 - object->table_20[index].z;
            if (difference < 0.0f) {
                difference = lbl_8034C73C * difference;
            }
            if (difference > object->limit_z_3C) {
                result = 0;
            }
        }
    }
    return result;
}

/* Writes one XYZ point into the stream (stride from the kind table, as chunk_edit_read_vertex_position reads it). */
static inline void set_point(ChunkEditWaveVerticesDescriptor *descriptor, u16 index,
                             f32 x, f32 y, f32 z) {
    f32 *point = descriptor->values;

    point += vertex_chunk_stride_words[(u8)descriptor->kind - 0x20] * index;
    point[0] = x;
    point[1] = y;
    point[2] = z;
}

/* 65536/360 angle units per degree. */
static inline s32 degrees_to_angle(f32 degrees) {
    degrees = lbl_8034C75C * degrees;
    return (s32)degrees;
}

int chunk_edit_wave_vertices(ChunkEditWaveVerticesInput *target,
                ChunkEditWaveVerticesPayload *payload,
                f32 value)
{
    ChunkEditWaveVerticesDescriptor descriptor;
    u16 index;
    f32 weight;

    if (chunk_edit_describe_vertex_chunk(target, &descriptor) == 0) {
        return 2;
    }

    descriptor.owner = target;
    for (index = 0; index < descriptor.count; index++) {
        if (payload->samples_14 != 0) {
            f32 sample = payload->samples_14[index];
            f32 x, y, z;
            int valid = vertex_valid(payload, index, sample);

            if (valid != 0) {
                f32 sine;

                if (payload->speed_2C > 0.0f) {
                    weight = (payload->max_1C - sample) /
                             (payload->max_1C * payload->speed_2C);
                    if (weight >= 1.0f) {
                        weight = 1.0f;
                    }
                } else if (payload->speed_2C < 0.0f) {
                    weight = sample /
                             (payload->max_1C * (f32)__fabs(payload->speed_2C));
                    if (weight >= 1.0f) {
                        weight = 1.0f;
                    }
                } else {
                    weight = 1.0f;
                }

                sample += value;
                sine = angle_sine_16bit(degrees_to_angle(sample * payload->phase_0C));
                if (payload->table_20 != 0) {
                    ChunkEditWaveVerticesVec3 *table = payload->table_20;
                    switch (payload->mode_25) {
                    default:
                        x = table[index].x;
                        y = table[index].y + weight * (sine * payload->scale_10);
                        z = table[index].z;
                        break;
                    case 1:
                        x = table[index].x + weight * (sine * payload->scale_10);
                        y = table[index].y;
                        z = table[index].z;
                        break;
                    case 2:
                        x = table[index].x;
                        y = table[index].y;
                        z = table[index].z + weight * (sine * payload->scale_10);
                        break;
                    }
                    set_point(&descriptor, index, x, y, z);
                } else {
                    return 2;
                }
            } else {
                if (payload->table_20 != 0) {
                    ChunkEditWaveVerticesVec3 *table = payload->table_20;
                    x = table[index].x;
                    y = table[index].y;
                    z = table[index].z;
                    set_point(&descriptor, index, x, y, z);
                } else {
                    return 2;
                }
            }
        }
    }

    fn_8024DA8C();
    return 0;
}

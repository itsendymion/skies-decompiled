typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipWakeTrailBuildObject {
    float *vertices;
    u32 *codes;
    s16 *indices;
    u32 unknown_0c;
} ShipWakeTrailBuildObject;

extern const float lbl_8034B5F8;
extern const float lbl_8034B5E0;
extern const float lbl_8034B618;
extern const float lbl_8034B61C;
extern const float lbl_8034B620;
extern const float lbl_8034B624;
extern const float lbl_8034B630;
extern const float lbl_8034B628;
extern const float lbl_8034B62C;
extern const float wake_segment_max_widths[24];
extern float ship_wake_speed;

extern float math_signed_sqrt(float value);
extern void *heap_allocate_zeroed(int heap, u32 size);
extern void heap_free(int heap, void *memory);
extern void primitive_begin_textured_strip_3d(int mode);
extern void primitive_draw_textured_strip_3d(void *vertex, int mode);
extern void primitive_end_textured_strip_3d(void);
extern int heap_current_index;

void ship_wake_trail_build(ShipWakeTrailBuildObject *object, float *first, float *second,
                 float *limit) {
    ShipWakeTrailBuildObject *obj = object;
    float value;
    int i;
    void *memory;

    value = lbl_8034B618;
    for (i = 0; i < 24; i++) {
        obj->vertices[i * 6 + 4] = value;
        obj->vertices[i * 6 + 1] = value;
        if (limit[i] > lbl_8034B5F8) value -= lbl_8034B61C;
    }

    for (i = 0; i < 24; i++) {
        float dx = first[i] - first[i + 1];
        float dz = second[i] - second[i + 1];
        float scale = wake_segment_max_widths[i] < limit[i] ? wake_segment_max_widths[i] : limit[i];
        float length;

        length = scale / math_signed_sqrt(dx * dx + dz * dz);
        dx *= length;
        dz *= length;
        obj->vertices[i * 6 + 0] = dz + first[i];
        obj->vertices[i * 6 + 2] = second[i] - dx;
        obj->vertices[i * 6 + 3] = first[i] - dz;
        obj->vertices[i * 6 + 5] = dx + second[i];
    }

    if (ship_wake_speed > lbl_8034B5E0) {
        for (i = 23; i > 0; i--) {
            object->indices[i * 4 + 0] = 0;
            object->indices[i * 4 + 1] = object->indices[i * 4 - 3];
            object->indices[i * 4 + 2] = 0x100;
            object->indices[i * 4 + 3] = object->indices[i * 4 - 1];
        }
        object->indices[0] = 0;
        object->indices[1] =
            (s16)(lbl_8034B620 * ship_wake_speed + object->indices[5]);
        object->indices[2] = 0x100;
        object->indices[3] = object->indices[1];
    }

    memory = heap_allocate_zeroed(heap_current_index, 0x480);
    if (memory != 0) {
        struct Output {
            float x;
            float y;
            float z;
            float s;
            float t;
            u32 code;
        };
        ShipWakeTrailBuildObject *source;
        struct Output *out;

        out = (struct Output *)memory;
        source = object;

        for (i = 0; i < 48; i++) {
            out->x = source->vertices[i * 3 + 0];
            out->y = source->vertices[i * 3 + 1];
            out->z = source->vertices[i * 3 + 2];
            out->s = lbl_8034B624 * source->indices[i * 2 + 0];
            out->t = lbl_8034B624 * source->indices[i * 2 + 1];
            out->code = source->codes[i];
            out++;
            source++;
        }
        out = (struct Output *)memory;
        primitive_begin_textured_strip_3d(1);
        for (i = 0; i < 46; i++) {
            primitive_draw_textured_strip_3d(out, 3);
            out++;
        }
        primitive_end_textured_strip_3d();
        heap_free(heap_current_index, memory);
    }
}

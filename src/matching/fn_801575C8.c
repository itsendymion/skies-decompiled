typedef struct VecAngles {
    float position[3];
    int angle[3];
} VecAngles;

typedef unsigned char u8;

typedef struct ShipLaneSampleWithFacingBasis {
    float position[3];
    u8 tail_0C[0x18];
} ShipLaneSampleWithFacingBasis;

typedef struct Vec3 {
    float value[3];
} Vec3;

extern const double lbl_8034A918;
extern void ship_lane_table_sample(void *out, int index, float value);
extern void direction_to_masked_rotation(int *out, Vec3 *vec);

void ship_lane_sample_with_facing(VecAngles *arg0, int arg1, double arg2) {
    ShipLaneSampleWithFacingBasis next;
    int angles[3];
    Vec3 delta;

    ship_lane_table_sample(arg0, arg1, (float)arg2);
    ship_lane_table_sample(&next, arg1, (float)(lbl_8034A918 + arg2));

    delta.value[0] = arg0->position[0] - next.position[0];
    delta.value[1] = arg0->position[1] - next.position[1];
    delta.value[2] = arg0->position[2] - next.position[2];

    direction_to_masked_rotation(angles, &delta);

    arg0->angle[0] = angles[0];
    arg0->angle[1] = angles[1];
    arg0->angle[2] = angles[2];
}

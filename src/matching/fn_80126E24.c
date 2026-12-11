typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipPositionsWithin10ThenSampleBasis {
    float field_00;
    float field_04;
    float field_08;
    s32 field_0C[3];
    u8 field_18[0x0C];
} ShipPositionsWithin10ThenSampleBasis;

extern void ship_lane_table_sample(ShipPositionsWithin10ThenSampleBasis *out, s32 mode, float angle);

s32 ship_positions_within_10_then_sample(void *unused, float first_angle, float second_angle) {
    ShipPositionsWithin10ThenSampleBasis first;
    ShipPositionsWithin10ThenSampleBasis second;

    ship_lane_table_sample(&first, 1, first_angle);
    ship_lane_table_sample(&second, 1, second_angle);

    {
        s32 *second_coords = second.field_0C;
        s32 *first_coords = first.field_0C;
        s16 i;

        for (i = 0; i < 3; i++) {
            s32 delta = *first_coords - *second_coords;

            if (((float)delta <= -10.0f) |
                ((float)delta >= 10.0f)) {
                return 1;
            }
            second_coords++;
            first_coords++;
        }
    }

    return 0;
}

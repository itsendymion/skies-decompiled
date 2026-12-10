typedef unsigned char u8;

typedef struct Fn801568F8Basis {
    float field_00;
    float field_04;
    float field_08;
    u8 pad_0C[0x18];
} Fn801568F8Basis;

typedef struct Fn801568F8Vec3 {
    float x;
    float y;
    float z;
} Fn801568F8Vec3;

extern const float lbl_8034A8F8;
extern void ship_lane_table_sample(Fn801568F8Basis *out, void *object, float angle);
extern void vector_length(Fn801568F8Vec3 *vector);

void ship_direction_negated_submit(void *first, void *second, float first_angle,
                 float second_angle)
{
    Fn801568F8Basis first_basis;
    Fn801568F8Basis second_basis;
    Fn801568F8Vec3 vector;

    ship_lane_table_sample(&first_basis, second, first_angle);
    ship_lane_table_sample(&second_basis, first, second_angle);

    vector.x = first_basis.field_00 - second_basis.field_00;
    vector.y = lbl_8034A8F8;
    vector.z = first_basis.field_08 - second_basis.field_08;
    vector.x = -vector.x;
    vector.y = -vector.y;
    vector.z = -vector.z;
    vector_length(&vector);
}

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct FieldShipAimAtWaypointConfig {
    unsigned char pad_00[0x2C];
    u32 field_2C;
    s32 field_30;
    s32 field_34;
    unsigned char pad_38[0x04];
    s32 points_3C[1];
} FieldShipAimAtWaypointConfig;

typedef struct FieldShipAimAtWaypointOwner {
    unsigned char pad_00[0x10];
    FieldShipAimAtWaypointConfig *field_10;
} FieldShipAimAtWaypointOwner;

typedef struct FieldShipAimAtWaypointObj {
    unsigned char pad_00[0x38];
    Vec3f position;
    s32 angle_44;
    s32 angle_48;
    s32 field_4C;
    unsigned char pad_50[0x178];
    FieldShipAimAtWaypointOwner *owner_1C8;
    unsigned char pad_1CC[0x40];
    s32 angle_20C;
    s32 point_index_210;
    unsigned char pad_214[0x38];
    Vec3f direction_24C;
} FieldShipAimAtWaypointObj;

extern unsigned char event_flag_bits[];

extern f32 lbl_80349A70;
extern f32 lbl_80349A90;
extern f64 lbl_80349AE0;
extern f32 lbl_80349AE8;
extern const f32 lbl_80349AF0;

extern f32 math_signed_sqrt(f64 value);
extern f32 vector_dot_product(Vec3f *arg0, Vec3f *arg1);
extern f64 fn_80262990(f32 value);
extern f64 fn_802629B0(f32 y, f32 x);
extern void vector_normalise(Vec3f *vec);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 arg0);
extern void render_matrix_rotate_about_axis(s32 arg0, Vec3f *axis, s32 angle);
extern void render_matrix_transform_direction(s32 arg0, Vec3f *src, Vec3f *dst);
extern void render_matrix_pop(void);

#pragma fp_contract on
void field_ship_aim_at_waypoint(FieldShipAimAtWaypointObj *obj) {
    Vec3f delta;
    Vec3f axis;
    f32 length;
    f32 product;
    f32 angle_f;
    s32 limit;
    s32 neg_limit;
    s32 angle;
    s32 no_heading;
    FieldShipAimAtWaypointConfig *config;
    s32 *points;
    s32 offset;

    config = obj->owner_1C8->field_10;
    offset = obj->point_index_210 * 3;
    limit = (s32)(lbl_80349AE0 * ((f64)config->field_2C));
    neg_limit = -limit;
    points = config->points_3C;

    if ((*(u32 *)(event_flag_bits + 0x88) & 0x8000) == 0) {
        delta.x = (f32)points[offset] - obj->position.x;
        delta.y = (f32)points[offset + 1] - obj->position.y;
        delta.z = (f32)points[offset + 2] - obj->position.z;

        axis.x = (obj->direction_24C.y * delta.z) -
                 (obj->direction_24C.z * delta.y);
        axis.y = (obj->direction_24C.z * delta.x) -
                 (obj->direction_24C.x * delta.z);
        axis.z = (obj->direction_24C.x * delta.y) -
                 (obj->direction_24C.y * delta.x);

        if (0.0f != axis.x || 0.0f != axis.y || 0.0f != axis.z) {
            length = math_signed_sqrt((delta.x * delta.x) +
                                 (delta.y * delta.y) +
                                 (delta.z * delta.z));
            product = math_signed_sqrt(
                (obj->direction_24C.x * obj->direction_24C.x) +
                (obj->direction_24C.y * obj->direction_24C.y) +
                (obj->direction_24C.z * obj->direction_24C.z));
            product *= length;
            angle_f = vector_dot_product(&obj->direction_24C, &delta) /
                      product;
            angle = (s32)(lbl_80349AE8 * (f32)fn_80262990(angle_f));

            if (angle > 0) {
                while (angle >= 0x8000) {
                    angle -= 0x10000;
                }
            } else {
                while (angle < -0x8000) {
                    angle += 0x10000;
                }
            }

            vector_normalise(&axis);
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_set_identity(0);

            if (angle > limit) {
                render_matrix_rotate_about_axis(0, &axis, limit);
            } else if (angle < neg_limit) {
                render_matrix_rotate_about_axis(0, &axis, neg_limit);
            } else {
                render_matrix_rotate_about_axis(0, &axis, angle);
            }

            render_matrix_transform_direction(0, &obj->direction_24C, &obj->direction_24C);
            render_matrix_pop();
        }

        obj->angle_44 = -(s32)(182.04445f * (200.0f * obj->direction_24C.y));

        if (obj->angle_44 > 0x2000) {
            obj->angle_44 = 0x2000;
        } else if (obj->angle_44 < -0x2000) {
            obj->angle_44 = -0x2000;
        }

        no_heading = 0;
        if (lbl_80349A70 == obj->direction_24C.x &&
            lbl_80349A70 == obj->direction_24C.z) {
            no_heading = 1;
        }
        if (no_heading != 0) {
            angle = 0;
        } else {
            angle = (s32)(lbl_80349A90 *
                          (f32)fn_802629B0(obj->direction_24C.z,
                                          obj->direction_24C.x));
        }
        angle = 0x4000 - angle;
        obj->angle_48 = angle;
        obj->angle_20C = angle;
    }
}
#pragma fp_contract reset

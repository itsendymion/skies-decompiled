typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct PursuerSteerTowardShipConfig {
    unsigned char pad_00[0x2C];
    u32 field_2C;
    s32 field_30;
    s32 field_34;
} PursuerSteerTowardShipConfig;

typedef struct PursuerSteerTowardShipOwner {
    unsigned char pad_00[0x10];
    PursuerSteerTowardShipConfig *field_10;
} PursuerSteerTowardShipOwner;

typedef struct PursuerSteerTowardShipObj {
    unsigned char pad_00[0x38];
    Vec3f position;
    s32 angle_44;
    s32 angle_48;
    s32 field_4C;
    unsigned char pad_50[0x178];
    PursuerSteerTowardShipOwner *owner_1C8;
    unsigned char pad_1CC[0x40];
    s32 angle_20C;
    unsigned char pad_210[0x3C];
    Vec3f direction_24C;
} PursuerSteerTowardShipObj;

extern unsigned char event_flag_bits[];
extern PursuerSteerTowardShipObj *player_actor;
extern s32 player_ship_placed;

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
/* Mover callback (field_ship_route_saved_task/fn_800FB6F4): turns the heading +0x24C toward
   the player by at most the configured limit, moves the object, then eases
   pitch, sets yaw and filters bank. */
void pursuer_steer_toward_ship(PursuerSteerTowardShipObj *obj) {
    Vec3f delta;
    Vec3f axis;
    f32 length;
    f32 product;
    f32 angle_f;
    s32 limit;
    s32 neg_limit;
    s32 angle;
    s32 target_pitch;
    s32 difference;
    s32 no_heading;

    /* 1.82 ~ 182.04/100: config +0x2C to 16-bit angle units. */
    limit = (s32)(lbl_80349AE0 *
                  ((f64)obj->owner_1C8->field_10->field_2C));
    neg_limit = -limit;

    if ((*(u32 *)(event_flag_bits + 0x88) & 0x8000) == 0 &&
        player_actor != 0 && player_ship_placed != 0) {
        delta.x = player_actor->position.x - obj->position.x;
        delta.y = player_actor->position.y - obj->position.y;
        delta.z = player_actor->position.z - obj->position.z;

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
            /* acos of the normalised dot product; 10430.38 = 65536/(2*pi). */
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

        obj->position.x += obj->direction_24C.x;
        obj->position.y += obj->direction_24C.y;
        obj->position.z += obj->direction_24C.z;

        target_pitch = (s32)(182.04445f *
                             (200.0f * obj->direction_24C.y));
        obj->angle_44 = (s32)((f32)obj->angle_44 +
                              (((f32)-target_pitch - (f32)obj->angle_44) /
                               lbl_80349AF0));

        /* Pitch clamp: 0x1555 = 30 degrees. */
        if (obj->angle_44 > 0x1555) {
            obj->angle_44 = 0x1555;
        } else if (obj->angle_44 < -0x1555) {
            obj->angle_44 = -0x1555;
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
        obj->angle_48 = 0x4000 - angle;

        /* Bank filter mode from config +0x34; +0x30 is the gain. */
        switch (obj->owner_1C8->field_10->field_34) {
        case 1:
            difference = obj->angle_48 - obj->angle_20C;
            if (difference > 0) {
                while (difference >= 0x8000) {
                    difference -= 0x10000;
                }
            } else {
                while (difference < -0x8000) {
                    difference += 0x10000;
                }
            }
            difference *= obj->owner_1C8->field_10->field_30;
            obj->field_4C = (difference +
                             (obj->field_4C * 7)) >> 3;
            obj->angle_20C = obj->angle_48;
            break;
        case 2:
            difference = obj->angle_20C - obj->angle_48;
            if (difference > 0) {
                while (difference >= 0x8000) {
                    difference -= 0x10000;
                }
            } else {
                while (difference < -0x8000) {
                    difference += 0x10000;
                }
            }
            difference *= obj->owner_1C8->field_10->field_30;
            obj->field_4C = (difference +
                             (obj->field_4C * 3)) >> 2;
            obj->angle_20C = obj->angle_48;
            break;
        }
    }
}
#pragma fp_contract reset

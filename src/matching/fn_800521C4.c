typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Matrix {
    f32 values[4][4];
} Matrix;

extern const f32 lbl_80348748;
extern const f32 lbl_803487A0;
extern const f32 lbl_803487A4;
extern const f32 lbl_803487A8;
extern const f32 lbl_803487AC;
extern const f32 lbl_803487B0;
extern void battle_camera_install_body(int, void *);
extern void battle_camera_copy_eye(f32 *);
extern void battle_camera_copy_target(f32 *);
extern void battle_camera_copy_state_64(f32 *);
extern void battle_vector_copy(Vec3f *, Vec3f *);
extern void battle_character_scaled_position(Vec3f *, int, f32, f32);
extern void battle_character_last_node_position(void *, Vec3f *);
extern void battle_status_window_reset_forward(void);
extern void battle_camera_offset_from_two_points(Vec3f *, Vec3f *, Vec3f *, f32, f32);
extern void curve_cubic_bezier(Vec3f *, Vec3f *, int, f32);
extern void matrix_translate_then_rotate(Matrix *, Vec3f *, Vec3f *, int);
extern void render_matrix_invert(Matrix *);
extern void battle_point_transform_optional(Vec3f *, Vec3f *, Matrix *);
extern void direction_angles_from_a_to_b(Vec3f *, Vec3f *, Vec3f *);
extern void battle_characters_set_fade_near_eye(u8, int);

void battle_camera_action_swing_to_actor_point(u8 *object) {
    u8 *context;
    u8 *resource = *(u8 **)(*(u8 **)(*(u8 **)(object + 0x74) + 0x24) + 0x4C);
    context = *(u8 **)(object + 0x74);

    switch (*(s16 *)(object + 0x10E)) {
    case 0:
        if (*(s16 *)(object + 0x70) < *(s16 *)(*(u8 **)(object + 0x178) + 0x18)) {
            goto state_one_check;
        }

        battle_camera_install_body(1, object);
        battle_camera_copy_eye((f32 *)(object + 0x20));
        battle_camera_copy_target((f32 *)(object + 0x38));
        battle_camera_copy_state_64((f32 *)(object + 0x2C));
        battle_vector_copy((Vec3f *)(object + 0x20), (Vec3f *)(object + 0x8C));
        battle_vector_copy((Vec3f *)(object + 0x20), (Vec3f *)(object + 0x114));
        battle_character_scaled_position((Vec3f *)(object + 0x98),
                    *(signed char *)(*(u8 **)(*(u8 **)(context + 0x24) + 0x4C)),
                    lbl_80348748, lbl_80348748);
        battle_character_last_node_position(context, (Vec3f *)(object + 0x100));

        {
            u8 *point = object;
            s16 index = 0;

            for (; index < 3; index++) {
                if (*(f32 *)(point + 0x20) != *(f32 *)(point + 0x98) ||
                    *(f32 *)(point + 0x38) != *(f32 *)(point + 0x100)) {
                    break;
                }
                point += 4;
            }

            if (index == 3) {
                *(f32 *)(object + 0xD8) = lbl_80348748;
                *(s16 *)(object + 0x10E) = 2;
                *(s16 *)(object + 0x10C) = 5;
                goto state_zero_finish;
            }
        }

        *(s16 *)(object + 0x10E) = 1;
        battle_vector_copy((Vec3f *)(object + 0x98), (Vec3f *)(object + 0x138));
        battle_camera_offset_from_two_points((Vec3f *)(object + 0x120), (Vec3f *)(object + 0x8C),
                    (Vec3f *)(object + 0x98), lbl_80348748, lbl_803487A0);
        battle_camera_offset_from_two_points((Vec3f *)(object + 0x12C), (Vec3f *)(object + 0x8C),
                    (Vec3f *)(object + 0x98), lbl_80348748, lbl_803487A4);
        battle_vector_copy((Vec3f *)(object + 0x38), (Vec3f *)(object + 0x8C));
        battle_vector_copy((Vec3f *)(object + 0x38), (Vec3f *)(object + 0x144));
        battle_vector_copy((Vec3f *)(object + 0x100), (Vec3f *)(object + 0x168));
        battle_camera_offset_from_two_points((Vec3f *)(object + 0x150), (Vec3f *)(object + 0x8C),
                    (Vec3f *)(object + 0x100), lbl_80348748, lbl_803487A0);
        battle_camera_offset_from_two_points((Vec3f *)(object + 0x15C), (Vec3f *)(object + 0x8C),
                    (Vec3f *)(object + 0x100), lbl_80348748, lbl_803487A4);
        *(s16 *)(object + 0x10C) = 15;
        *(s16 *)(*(u8 **)(object + 0x178) + 0x20) = 15;
    state_zero_finish:
        if ((*(u32 *)(*(u8 **)(object + 0x178) + 0x10) & 0x10000000) == 0) {
            battle_status_window_reset_forward();
        }
        *(f32 *)(object + 0xD8) = lbl_80348748;

    state_one_check:
        if (*(s16 *)(object + 0x10E) != 1) {
            goto dispatch_end;
        }

    case 1:
        if (*(s16 *)(object + 0x10C) != 0) {
            curve_cubic_bezier((Vec3f *)(object + 0x144), (Vec3f *)(object + 0x38), 0,
                        *(f32 *)(object + 0xD8));
            curve_cubic_bezier((Vec3f *)(object + 0x114), (Vec3f *)(object + 0x20), 0,
                        *(f32 *)(object + 0xD8));
            *(f32 *)(object + 0xD8) += lbl_803487A8;
            *(s16 *)(object + 0x10C) -= 1;
            goto state_one_finish;
        }

        {
            Matrix local;
            Vec3f result;
            u8 *resource_owner = *(u8 **)(context + 0x24);

            matrix_translate_then_rotate(&local, (Vec3f *)(resource_owner + 0x1C),
                        (Vec3f *)(resource_owner + 0x28), 0);
            render_matrix_invert(&local);
            battle_point_transform_optional((Vec3f *)(object + 0x20), &result, &local);
            if (result.x >= lbl_80348748) {
                *(f32 *)(object + 0xDC) = lbl_803487AC;
            } else {
                *(f32 *)(object + 0xDC) = lbl_803487B0;
            }
            battle_vector_copy((Vec3f *)(object + 0x98), (Vec3f *)(object + 0x20));
            battle_vector_copy((Vec3f *)(object + 0x100), (Vec3f *)(object + 0x38));
            *(f32 *)(object + 0xD8) = lbl_80348748;
            *(u32 *)(resource + 0xF0) &= ~0x02000000U;
            *(s16 *)(object + 0x10E) = 3;
        }

    state_one_finish:
        direction_angles_from_a_to_b((Vec3f *)(object + 0x2C), (Vec3f *)(object + 0x38),
                    (Vec3f *)(object + 0x20));
        battle_status_window_reset_forward();
        goto dispatch_end;

    case 2:
        battle_status_window_reset_forward();
        if (*(s16 *)(object + 0x10C) != 0) {
            battle_character_scaled_position((Vec3f *)(object + 0x20),
                        *(signed char *)(*(u8 **)(*(u8 **)(context + 0x24) + 0x4C)),
                        *(f32 *)(object + 0xD8), lbl_80348748);
            battle_character_last_node_position(context, (Vec3f *)(object + 0x38));
            direction_angles_from_a_to_b((Vec3f *)(object + 0x2C), (Vec3f *)(object + 0x38),
                        (Vec3f *)(object + 0x20));
            *(s16 *)(object + 0x10C) -= 1;
            goto dispatch_end;
        }
        *(u32 *)(resource + 0xF0) &= ~0x02000000U;
        *(s16 *)(object + 0x10E) = 3;

    case 3:
        battle_character_scaled_position((Vec3f *)(object + 0x20),
                    *(signed char *)(*(u8 **)(*(u8 **)(context + 0x24) + 0x4C)),
                    *(f32 *)(object + 0xD8), lbl_80348748);
        battle_character_last_node_position(context, (Vec3f *)(object + 0x38));
        direction_angles_from_a_to_b((Vec3f *)(object + 0x2C), (Vec3f *)(object + 0x38),
                    (Vec3f *)(object + 0x20));
        goto dispatch_end;
    }

dispatch_end:
    battle_characters_set_fade_near_eye(*(u8 *)(resource + 0x00), -1);
}

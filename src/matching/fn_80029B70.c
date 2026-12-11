typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef signed char s8;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef struct Vec2f {
    f32 x, y;
} Vec2f;
typedef struct Matrix34 {
    f32 m[3][4];
} Matrix34;

#pragma fp_contract on

typedef struct BattleNameLabelPlaceObj {
    u32 flags;
    s32 state;
    s32 field_08;
    s16 field_0C;
    s16 field_0E;
    s16 mode;
    s16 field_12;
    s32 field_14;
    char pad_18[0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 target_x;
    f32 target_y;
    f32 target_z;
    f32 field_64;
    f32 delta_y;
    char pad_6C[0x1C];
    f32 output_x;
    f32 output_y;
    char pad_90[0x164];
    void *owner;
    s16 field_1F8;
} BattleNameLabelPlaceObj;

extern void battle_camera_copy_eye(Vec3f *out);
extern void battle_camera_copy_target(Vec3f *out);
extern f32 battle_vector_magnitude(Vec3f *value);
extern f32 vector_dot_product(const Vec3f *a, const Vec3f *b);
extern double fn_80262990(double value);
extern void render_matrix_project_to_screen(Matrix34 *matrix, const Vec3f *input, Vec2f *output);
extern double fn_802623AC(double value);
extern void battle_status_window_avoid_overlap(BattleNameLabelPlaceObj *obj);
extern s32 battle_previous_selected_slot;
extern s32 battle_selected_slot;

extern const f32 lbl_803484BC;
extern const f32 lbl_803484C0;
extern const f32 lbl_803484C4;
extern const f32 lbl_803484D0;
extern const f32 lbl_803484DC;
extern const f32 lbl_803484E4;
extern const f32 lbl_803484E8;
extern const f32 lbl_803484EC;

extern BattleNameLabelPlaceObj *battle_status_windows[];
void battle_name_label_place(BattleNameLabelPlaceObj *obj, s8 command, u32 token) {
    Vec2f projected;
    Vec3f point, look, eye, direction, to_object;
    f32 length, angle;
    int visible, i;
    int horizontal;
    s16 vertical;
    obj->flags &= 0x7fffffffu;
    switch (command) {
    case 1:
        obj->y += obj->delta_y;
    case 0:
        if (obj->state == 0)
            visible = 1;
        else {
            battle_camera_copy_eye(&eye);
            battle_camera_copy_target(&look);
            direction.x = look.x - eye.x;
            direction.y = look.y - eye.y;
            direction.z = look.z - eye.z;
            to_object.x = obj->x - eye.x;
            to_object.y = obj->y - eye.y;
            to_object.z = obj->z - eye.z;
            length = battle_vector_magnitude(&direction) * battle_vector_magnitude(&to_object);
            angle = (float)fn_80262990(vector_dot_product(&direction, &to_object) / length);
            if (lbl_803484BC * (float)(int)(lbl_803484C0 * angle) <= lbl_803484C4)
                visible = 1;
            else
                visible = 0;
        }
        if (visible == 1 || ((obj->flags & 0x40000000) && obj->field_1F8 != 1) ||
            (obj->flags & 0x3fe00000) || obj->field_08 == 0) {
            point.x = obj->x;
            point.y = obj->delta_y * lbl_803484DC + obj->y;
            point.z = obj->z;
            render_matrix_project_to_screen(0, &point, &projected);
            horizontal = (int)(float)fn_802623AC(projected.x);
            vertical = (float)fn_802623AC(projected.y);
            if (command == 1)
                vertical -= ((token >> 2) & 0x3f) * 24 + 8;
        } else {
            obj->flags |= 0x80000000u;
            if (obj->flags & 0x40000000)
                ((unsigned char *)obj->owner)[0x19] = 1;
            break;
        }
        if (((obj->flags & 0x40000000) && obj->field_1F8 != 1) ||
            (obj->flags & 0x3fe00000) || obj->field_08 == 0) {
            if (vertical > 400)
                vertical = 400;
            else if (vertical < 96)
                vertical = 96;
        } else if (vertical > 400 && vertical < 500)
            vertical = 400;
        obj->target_x = (s16)((u32)horizontal - 48u);
        obj->target_y = vertical;
        battle_status_window_avoid_overlap(obj);
        if ((obj->flags & 0x40000000) || obj->flags != 0 || obj->field_08 == 0) {
            if (obj->target_x <= lbl_803484D0)
                obj->target_x = lbl_803484D0;
            else if (obj->target_x >= 544.0f)
                obj->target_x = 544.0f;
        } else {
            if (lbl_803484E4 <= obj->target_x && obj->target_x <= lbl_803484D0)
                obj->target_x = lbl_803484D0;
            else if (544.0f <= obj->target_x && obj->target_x <= lbl_803484E8)
                obj->target_x = 544.0f;
        }
        break;
    case 2:
        if (obj->mode < 4) {
            vertical = obj->mode * 40 + 74;
            if (obj->mode == battle_selected_slot && battle_previous_selected_slot != obj->mode)
                obj->state = 0;
        } else {
            vertical = 74;
            for (i = 0; i < obj->mode - 4; i++) {
                if (battle_status_windows[i + 4] == 0)
                    vertical += 30;
                else if (battle_status_windows[i + 4]->field_1F8 == 3)
                    vertical += 38;
                else
                    vertical += 30;
            }
        }
        obj->target_x = lbl_803484EC;
        obj->target_y = vertical;
        break;
    }
    obj->output_x = obj->target_x;
    obj->output_y = obj->target_y;
    if (obj->state == 0) {
        obj->target_x = lbl_803484D0;
        obj->target_y = lbl_803484D0;
        obj->target_z = lbl_803484D0;
        obj->field_64 = lbl_803484D0;
        obj->field_14 = 0;
    }
}

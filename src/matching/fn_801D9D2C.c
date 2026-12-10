typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MotionApplyRecord {
    s32 type;
    s32 active;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 pair_a;
    f32 pair_b;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
} MotionApplyRecord;

extern f32 lbl_8034BE68;

extern void render_matrix_transform_point(s32, f32 *, f32 *);
extern void vector_normalise(f32 *);
extern void render_matrix_transform_direction(s32, f32 *, f32 *);
extern void simple_light1_set_direction(f32, f32, f32);
extern void simple_light1_set_gains(f32, f32);
extern void simple_light1_set_colour(f32, f32, f32);
extern void simple_light2_set_direction(f32, f32, f32);
extern void simple_light2_set_gains(f32, f32);
extern void simple_light2_set_colour(f32, f32, f32);
extern void light_bank1_set_ambient(f32, f32, f32);
extern void light_bank2_set_ambient(f32, f32, f32);
extern void light_bank1_switch(s32, s32);
extern void light_bank1_set_directional(s32, f32, f32, f32);
extern void light_bank1_set_colour(s32, f32, f32, f32);
extern void light_bank1_set_point(s32, f32, f32, f32);
extern void light_bank1_set_range(s32, f32, f32);
extern void light_bank2_switch(s32, s32);
extern void light_bank2_set_directional(s32, f32, f32, f32);
extern void light_bank2_set_colour(s32, f32, f32, f32);
extern void light_bank2_set_point(s32, f32, f32, f32);
extern void light_bank2_set_range(s32, f32, f32);

void scene_light_give_record(MotionApplyRecord *records,
                 s32 slot,
                 s32 transform)
{
    s32 index = slot;
    MotionApplyRecord *record;
    f32 transformed[3];
    f32 output[3];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 pair_a;
    f32 pair_b;

    output[0] = output[1] = output[2] =
        pair_a = pair_b = scale_x = scale_y = scale_z = lbl_8034BE68;

    record = records + index;

    switch (index) {
    case 0:
    case 1:
        if (record->active == 1) {
            if (transform != 0) {
                render_matrix_transform_point(0, &record->pos_x, transformed);
                transformed[0] = record->pos_x;
                transformed[1] = record->pos_y;
                transformed[2] = record->pos_z;
                vector_normalise(transformed);
                render_matrix_transform_direction(0, transformed, output);
            }
            pair_a = record->pair_a;
            pair_b = record->pair_b;
            scale_x = record->scale_x;
            scale_y = record->scale_y;
            scale_z = record->scale_z;
        }
        if (index == 0) {
            simple_light1_set_direction(output[0], output[1], output[2]);
            simple_light1_set_gains(pair_a, pair_b);
            simple_light1_set_colour(scale_x, scale_y, scale_z);
        } else {
            simple_light2_set_direction(output[0], output[1], output[2]);
            simple_light2_set_gains(pair_a, pair_b);
            simple_light2_set_colour(scale_x, scale_y, scale_z);
        }
        break;
    case 2:
    case 7:
        if (record->active == 1) {
            scale_x = record->scale_x;
            scale_y = record->scale_y;
            scale_z = record->scale_z;
        }
        if (index == 2) {
            light_bank1_set_ambient(scale_x, scale_y, scale_z);
        } else {
            light_bank2_set_ambient(scale_x, scale_y, scale_z);
        }
        break;
    case 3:
        light_bank1_switch(1, record->active);
        if (record->active != 0) {
            if (transform != 0) {
                output[0] = record->pos_x;
                output[1] = record->pos_y;
                output[2] = record->pos_z;
                vector_normalise(output);
                light_bank1_set_directional(1, output[0], output[1], output[2]);
            }
            light_bank1_set_colour(1, record->scale_x, record->scale_y, record->scale_z);
        }
        break;
    case 4:
    case 5:
    case 6:
        index -= 2;
        light_bank1_switch(index, record->active);
        if (record->active != 0) {
            if (transform != 0) {
                light_bank1_set_point(index, record->pos_x, record->pos_y, record->pos_z);
            }
            light_bank1_set_range(index, record->pair_a, record->pair_b);
            light_bank1_set_colour(index, record->scale_x, record->scale_y, record->scale_z);
        }
        break;
    case 8:
        light_bank2_switch(1, record->active);
        if (record->active != 0) {
            if (transform != 0) {
                output[0] = record->pos_x;
                output[1] = record->pos_y;
                output[2] = record->pos_z;
                vector_normalise(output);
                light_bank2_set_directional(1, output[0], output[1], output[2]);
            }
            light_bank2_set_colour(1, record->scale_x, record->scale_y, record->scale_z);
        }
        break;
    case 9:
    case 10:
    case 11:
        index -= 7;
        light_bank2_switch(index, record->active);
        if (record->active != 0) {
            if (transform != 0) {
                light_bank2_set_point(index, record->pos_x, record->pos_y, record->pos_z);
            }
            light_bank2_set_range(index, record->pair_a, record->pair_b);
            light_bank2_set_colour(index, record->scale_x, record->scale_y, record->scale_z);
        }
        break;
    }
}

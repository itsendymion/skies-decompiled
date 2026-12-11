typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct EffectRecordsApplyImpulseVec2 {
    f32 x;
    f32 y;
} EffectRecordsApplyImpulseVec2;

typedef struct EffectRecordsApplyImpulseVec3 {
    f32 x;
    f32 y;
    f32 z;
} EffectRecordsApplyImpulseVec3;

typedef struct EffectRecordsApplyImpulseRecord {
    u16 state_00;
    u8 pad_02[0x0A];
    s32 flag_0C;
    u8 pad_10[4];
    f32 x_14;
    u8 pad_18[4];
    s32 flag_1C;
    u8 pad_20[4];
    f32 y_24;
    u8 pad_28[4];
    s32 flag_2C;
    u8 pad_30[4];
    f32 z_34;
    u8 pad_38[4];
    s32 flag_3C;
    f32 velocity_y_40;
    f32 speed_y_44;
    u8 pad_48[4];
    s32 flag_4C;
    f32 velocity_x_50;
    f32 speed_x_54;
    u8 pad_58[0x34];
    f32 direction_x_8C;
    f32 direction_y_90;
    u8 pad_94[0x20];
} EffectRecordsApplyImpulseRecord;


extern double fn_802629B0(f32 y, f32 x);
extern f32 angle_cosine_16bit(s32 angle);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(s32 matrix, EffectRecordsApplyImpulseVec3 *source, EffectRecordsApplyImpulseVec3 *destination);
extern void render_matrix_pop(void);

void effect_records_apply_impulse(EffectRecordsApplyImpulseRecord *record, s32 count, EffectRecordsApplyImpulseVec2 *input)
{
    EffectRecordsApplyImpulseVec3 vector;
    EffectRecordsApplyImpulseVec3 result;
    f32 factor;
    f32 scale;
    f32 product;
    f32 x;
    f32 sign;
    f32 length;
    f32 y;
    f32 scaled;
    s32 i;
    s32 angle_b;
    s32 angle_a;

    y = input->y;
    x = input->x;
    sign = 1.0f;
    if (y < 0.0f) {
        sign = -1.0f;
        y = -y;
    }
    if (x) {
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = y;
    }
    product = y * x;
    scale = 10430.381f;
    factor = 100.0f;
    for (i = 0; i < count; i++, record++) {
        record->state_00 = 1;
        angle_a = (s32)(scale * (f32)fn_802629B0(record->direction_y_90, record->direction_x_8C));
        angle_b = (s32)(scale * (f32)fn_802629B0(record->direction_x_8C / angle_cosine_16bit(angle_a), x));
        length = x / angle_cosine_16bit(angle_b);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        vector.z = product / length;
        render_matrix_rotate_zyx(0, 0, angle_b, angle_a);
        render_matrix_transform_point(0, &vector, &result);
        render_matrix_pop();
        record->x_14 = record->x_14 + result.x;
        record->y_24 = record->y_24 + result.y;
        record->z_34 = result.z * sign + record->z_34;
        record->flag_0C = 1;
        record->flag_1C = 1;
        record->flag_2C = 1;
        scaled = factor * result.x;
        record->speed_x_54 = scaled * sign + record->speed_x_54;
        record->velocity_x_50 = result.x * sign + record->velocity_x_50;
        record->flag_4C = 1;
        scaled = factor * result.y;
        record->speed_y_44 = record->speed_y_44 - scaled * sign;
        record->velocity_y_40 = record->velocity_y_40 - result.y * sign;
        record->flag_3C = 1;
    }
}

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleStageWaveVerticesPoint {
    f32 x;
    f32 y;
    f32 z;
} BattleStageWaveVerticesPoint;

typedef struct BattleStageWaveVerticesObject {
    u8 pad_00[0x0C];
    f32 speed_0C;
    f32 scale_10;
    f32 *values_14;
    u8 pad_18[4];
    f32 lower_1C;
    BattleStageWaveVerticesPoint *points_20;
    u8 pad_24;
    s8 axis_25;
    u8 pad_26[6];
    f32 upper_2C;
} BattleStageWaveVerticesObject;

typedef struct BattleStageWaveVerticesDescriptor {
    s16 kind;
    s16 count;
    s16 field_04;
    u8 pad_06[2];
    f32 *values;
    void *owner;
} BattleStageWaveVerticesDescriptor;

extern u8 battle_stage_vertex_strides[];
extern const f32 lbl_80348128;

extern s32 chunk_edit_describe_vertex_chunk(void *input, BattleStageWaveVerticesDescriptor *descriptor);
extern s32 chunk_edit_test_vertex_bands(BattleStageWaveVerticesObject *object, s32 index, f32 value);
extern f32 angle_sine_16bit(s32 angle);
extern double __fabs(double value);

s32 battle_stage_wave_vertices(void *input, BattleStageWaveVerticesObject *object, f32 delta)
{
    BattleStageWaveVerticesDescriptor descriptor;
    f32 value;
    f32 rate;
    f32 wave;
    BattleStageWaveVerticesPoint *target;
    f32 *cursor;
    f32 x;
    f32 y;
    f32 z;
    u16 slot;
    s32 i;
    u16 index;
    s32 stride;

    if (chunk_edit_describe_vertex_chunk(input, &descriptor) == 0) {
        return 2;
    }
    descriptor.owner = input;
    for (i = 0; (slot = i) < descriptor.count; i++) {
        if (object->values_14 == 0) {
            continue;
        }
        value = object->values_14[(u16)i];
        index = i;
        if (chunk_edit_test_vertex_bands(object, i, value) != 0) {
            if (object->upper_2C > 0.0f) {
                rate = (object->lower_1C - value) / (object->lower_1C * object->upper_2C);
                if (rate >= 1.0f) {
                    rate = 1.0f;
                }
            } else if (object->upper_2C < 0.0f) {
                rate = value / (object->lower_1C * (f32)__fabs(object->upper_2C));
                if (rate >= 1.0f) {
                    rate = 1.0f;
                }
            } else {
                rate = 1.0f;
            }
            value += delta;
            value *= object->speed_0C;
            wave = angle_sine_16bit((s32)(lbl_80348128 * value));
            if (object->points_20 != 0) {
                switch (object->axis_25) {
                default:
                    stride = battle_stage_vertex_strides[(u8)descriptor.kind - 0x20];
                    cursor = descriptor.values;
                    cursor += stride * slot;
                    target = (BattleStageWaveVerticesPoint *)cursor;
                    target->y = rate * (wave * object->scale_10) + object->points_20[index].y;
                    break;
                case 1:
                    stride = battle_stage_vertex_strides[(u8)descriptor.kind - 0x20];
                    cursor = descriptor.values;
                    cursor += stride * slot;
                    target = (BattleStageWaveVerticesPoint *)cursor;
                    target->x = rate * (wave * object->scale_10) + object->points_20[index].x;
                    break;
                case 2:
                    stride = battle_stage_vertex_strides[(u8)descriptor.kind - 0x20];
                    cursor = descriptor.values;
                    cursor += stride * slot;
                    target = (BattleStageWaveVerticesPoint *)cursor;
                    target->z = rate * (wave * object->scale_10) + object->points_20[index].z;
                    break;
                }
            } else {
                return 2;
            }
        } else {
            BattleStageWaveVerticesPoint *points = object->points_20;
            if (points != 0) {
                stride = battle_stage_vertex_strides[(u8)descriptor.kind - 0x20];
                cursor = (f32 *)&points[index];
                x = cursor[0];
                y = cursor[1];
                z = cursor[2];
                cursor = descriptor.values;
                cursor += stride * slot;
                cursor[0] = x;
                cursor[1] = y;
                cursor[2] = z;
            } else {
                return 2;
            }
        }
    }
    return 0;
}

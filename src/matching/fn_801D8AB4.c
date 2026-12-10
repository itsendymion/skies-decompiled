typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct InterpolationRecord {
    u32 active;
    f32 start_value;
    u8 pad_08[0x0c];
    f32 end_value;
    u8 pad_18[0x0c];
    f32 step;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 current_value;
    u8 pad_38[0x0c];
    u32 duration;
    u32 elapsed;
    s32 delay;
} InterpolationRecord;

extern const f32 lbl_8034BE10;

void stepped_values_start_one(
    InterpolationRecord* record,
    u32 duration,
    s32 delay,
    f32 start_value,
    f32 end_value
) {
    record->elapsed = 0;
    if (duration == 0) {
        record->duration = 1;
    } else {
        record->duration = duration;
    }
    record->delay = delay;
    record->start_value = start_value;
    record->current_value = start_value;
    record->end_value = end_value;
    record->step = (start_value - end_value) / (f32)duration;
    record->field_28 = lbl_8034BE10;
    record->field_2c = lbl_8034BE10;
    record->field_30 = lbl_8034BE10;
    record->active = 1;
}

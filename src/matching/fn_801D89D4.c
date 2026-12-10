typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Interpolation4Record {
    u32 active;
    f32 start_x;
    f32 start_y;
    f32 start_z;
    f32 start_w;
    f32 end_x;
    f32 end_y;
    f32 end_z;
    f32 end_w;
    f32 step_x;
    f32 step_y;
    f32 step_z;
    f32 step_w;
    f32 current_x;
    f32 current_y;
    f32 current_z;
    f32 current_w;
    u32 duration;
    u32 elapsed;
    s32 delay;
} Interpolation4Record;

void stepped_values_start_four(
    Interpolation4Record* record,
    u32 duration,
    s32 delay,
    f32 start_x,
    f32 start_y,
    f32 start_z,
    f32 start_w,
    f32 end_x,
    f32 end_y,
    f32 end_z,
    f32 end_w
) {
    record->elapsed = 0;
    if (duration == 0) {
        record->duration = 1;
    } else {
        record->duration = duration;
    }
    record->delay = delay;
    record->start_x = start_x;
    record->current_x = start_x;
    record->start_y = start_y;
    record->current_y = start_y;
    record->start_z = start_z;
    record->current_z = start_z;
    record->start_w = start_w;
    record->current_w = start_w;
    record->end_x = end_x;
    record->end_y = end_y;
    record->end_z = end_z;
    record->end_w = end_w;
    record->step_x = (start_x - end_x) / (f32)duration;
    record->step_y = (start_y - end_y) / (f32)duration;
    record->step_z = (start_z - end_z) / (f32)duration;
    record->step_w = (start_w - end_w) / (f32)duration;
    record->active = 1;
}

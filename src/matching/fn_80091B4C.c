typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraProbeSampleHeightsVec3 {
    f32 x;
    f32 y;
    f32 z;
} CameraProbeSampleHeightsVec3;

typedef struct CameraProbeSampleHeightsResult {
    f32 x;
    f32 y;
    f32 z;
    f32 lower;
    f32 upper;
    s16 lower_valid;
    s16 upper_valid;
    u16 lower_flags;
    u16 upper_flags;
    u8 pad_1C[8];
} CameraProbeSampleHeightsResult;

extern const f32 lbl_80348B80;
extern const f32 lbl_80348B90;
extern s32 ground_heights_above_below(u32 selector, CameraProbeSampleHeightsResult *result, s32 count);
extern s32 camera_probe_height_valid(CameraProbeSampleHeightsResult *result);

#pragma fp_contract on
void camera_probe_sample_heights(s32 count, CameraProbeSampleHeightsVec3 *position,
                 CameraProbeSampleHeightsVec3 *velocity,
                 CameraProbeSampleHeightsResult *results) {
    CameraProbeSampleHeightsVec3 *current = position;
    CameraProbeSampleHeightsVec3 *step = velocity;
    s32 remaining;
    CameraProbeSampleHeightsResult *output;
    f32 time_step;
    f32 time;

    output = results;
    remaining = count;
    time = lbl_80348B80;
    time_step = time;

    do {
        f32 y;

        output->x = current->x += step->x;
        y = output->y = current->y + step->y * time;
        output->z = current->z += step->z;

        ground_heights_above_below(0, output, 1);
        if (camera_probe_height_valid(output) != 0) {
            if (output->upper_valid != 0 &&
                (output->upper_flags & 0x400) != 0) {
                y = output->upper;
            } else {
                f32 lower = lbl_80348B90 + output->upper;

                if (y < lower) {
                    y = lower;
                    if (output->lower_valid != 0 &&
                        (output->lower_flags & 0x400) != 0 &&
                        lower > output->lower) {
                        y = output->lower;
                    }
                }
            }
            step->y = (y - current->y) / time;
        } else {
            output->upper_valid = 0;
        }

        time += time_step;
        output->y = y;
        output++;
    } while (--remaining > 0);
}
#pragma fp_contract reset

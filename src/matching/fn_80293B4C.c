typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct MotionStartRecordInput {
    u32 word0;
    u32 word4;
    u16 half8;
    u16 halfA;
} MotionStartRecordInput;

typedef struct MotionStartRecordState {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
    u32 word10;
    f32 value14;
    u32 word18;
    u32 word1C;
    u32 field20;
    u32 word24;
    u32 word28;
    u32 word2C;
    u32 word30;
} MotionStartRecordState;

extern MotionStartRecordInput default_motion_header;
extern MotionStartRecordState *motion_dispatch;
extern u32 motion_vector_interpolators[2];
extern u32 motion_s32_angle_interpolators[2];
extern u32 motion_one_angle_interpolators;
extern u32 motion_s16_angle_readers[2];

static inline void finish_state(u32 selector)
{
    u32 first;

    first = motion_dispatch->word0;
    motion_dispatch->wordC = first;
    motion_dispatch->word10 = first + motion_dispatch->word4;
    motion_dispatch->word1C = 0;
    motion_dispatch->word24 = motion_vector_interpolators[selector];
    motion_dispatch->word28 = motion_s32_angle_interpolators[selector];
    motion_dispatch->word2C = motion_one_angle_interpolators;
    motion_dispatch->word30 = motion_s16_angle_readers[selector];
}

void motion_start_record(MotionStartRecordInput *input, f32 value)
{
    u32 step;
    u32 selector;

    if (input == 0) {
        input = &default_motion_header;
    }
    selector = (input->halfA & 0xC0) > 0;

    motion_dispatch->word0 = input->word0;
    motion_dispatch->word18 = input->word4;
    motion_dispatch->field20 = input->half8;
    motion_dispatch->value14 = value;
    motion_dispatch->word1C = 0;
    step = (input->halfA & ~0xC0) * 4;
    motion_dispatch->word4 = step;
    motion_dispatch->word8 = step + step;
    finish_state(selector);
}

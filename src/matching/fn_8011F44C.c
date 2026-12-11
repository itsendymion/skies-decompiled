typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct DiscoveryStepChildScaleChild {
    unsigned char pad_00[0x50];
    f32 value_50;
    f32 value_54;
    f32 value_58;
} DiscoveryStepChildScaleChild;

typedef struct DiscoveryStepChildScaleState {
    u32 flags_00;
    unsigned char pad_04[4];
    s32 frame_08;
    unsigned char pad_0C[4];
    s32 count_10;
    unsigned char pad_14[0x14];
    void *resource_28;
    unsigned char pad_2C[0x14];
    DiscoveryStepChildScaleChild *child_40;
} DiscoveryStepChildScaleState;

extern f32 lbl_8034A038;
extern f32 lbl_8034A044;
extern f32 lbl_8034A058;
extern f32 lbl_8034A05C;
extern void bspline_value_1d(void *resource, s32 mode, s32 channel, f32 *result, f32 frame);

void discovery_step_child_scale(DiscoveryStepChildScaleState *state)
{
    DiscoveryStepChildScaleChild *child;
    f32 progress;
    f32 sample;
    f32 value;

    child = state->child_40;
    if (state->frame_08 < 0) {
        progress = lbl_8034A038;
    } else {
        progress = (f32)state->count_10 / lbl_8034A058;
        if ((state->flags_00 & 0x100) != 0) {
            bspline_value_1d(state->resource_28, 5, 3, &sample, progress);
            value = lbl_8034A05C * sample * lbl_8034A044;
        } else {
            value = lbl_8034A038;
        }
    }

    child->value_50 = value;
    child->value_54 = 0.5f * progress + value;
    child->value_58 = value;

    if (state->frame_08 >= 0) {
        if (++state->count_10 >= 15) {
            state->count_10 = 0;
            state->flags_00 |= 8;
            state->flags_00 &= ~0x4u;
        }
    }
}

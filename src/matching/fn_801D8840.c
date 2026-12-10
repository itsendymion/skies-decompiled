typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct UpperAccessorDescriptor {
    u32 flags;
    f32 base0;
    f32 base1;
    f32 base2;
    f32 base3;
    f32 reset0;
    f32 reset1;
    f32 reset2;
    f32 reset3;
    f32 step0;
    f32 step1;
    f32 step2;
    f32 step3;
    f32 current0;
    f32 current1;
    f32 current2;
    f32 current3;
    s32 count;
    s32 cursor;
    s32 delay;
} UpperAccessorDescriptor;

void stepped_values_advance_four(UpperAccessorDescriptor* descriptor) {
    u32 flags;
    u16 reset_current;

    flags = descriptor->flags;
    reset_current = 0;

    if (flags & 0x80) {
        descriptor->delay = 0;
        reset_current = 1;
        descriptor->flags &= ~0x81;
    } else if (flags & 1) {
        if (descriptor->delay > 0) {
            descriptor->delay--;
        } else if (descriptor->cursor < descriptor->count) {
            if (flags & 8) {
                descriptor->current0 += descriptor->step0;
                descriptor->current1 += descriptor->step1;
                descriptor->current2 += descriptor->step2;
                descriptor->current3 += descriptor->step3;
            } else {
                descriptor->current0 -= descriptor->step0;
                descriptor->current1 -= descriptor->step1;
                descriptor->current2 -= descriptor->step2;
                descriptor->current3 -= descriptor->step3;
            }
            descriptor->cursor++;
        } else if (flags & 2) {
            if (!(flags & 4)) {
                descriptor->current0 = descriptor->base0;
                descriptor->current1 = descriptor->base1;
                descriptor->current2 = descriptor->base2;
                descriptor->current3 = descriptor->base3;
            } else if (flags & 8) {
                descriptor->flags = flags & ~8;
            } else {
                descriptor->flags = flags | 8;
            }
            descriptor->cursor = 0;
        } else {
            descriptor->flags = flags & ~1;
            reset_current = 1;
        }
    }

    if (reset_current == 1) {
        descriptor->current0 = descriptor->reset0;
        descriptor->current1 = descriptor->reset1;
        descriptor->current2 = descriptor->reset2;
        descriptor->current3 = descriptor->reset3;
    }
}

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern char fade_layer_tweens[];
extern char fade_layer_request[];

void fade_layer_tween_step(void) {
    s32 steps;

    steps = *(s32 *)(fade_layer_tweens + 0x24);
    if (steps > 0) {
        f32 target;
        f32 current;
        f32 step_count;
        step_count = (f32)steps;
        current = *(f32 *)(fade_layer_tweens + 0x08);
        target = *(f32 *)(fade_layer_tweens + 0x18);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x08) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x08) = current + ((target - current) / step_count);
            }
        }
        current = *(f32 *)(fade_layer_tweens + 0x0C);
        target = *(f32 *)(fade_layer_tweens + 0x1C);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x0C) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x0C) = current + ((target - current) / step_count);
            }
        }
        current = *(f32 *)(fade_layer_tweens + 0x10);
        target = *(f32 *)(fade_layer_tweens + 0x20);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x10) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x10) = current + ((target - current) / step_count);
            }
        }
        *(u32 *)(fade_layer_tweens + 0x00) = (unsigned char)(s32)*(f32 *)(fade_layer_tweens + 0x08);
        *(u32 *)(fade_layer_tweens + 0x00) <<= 8;
        *(u32 *)(fade_layer_tweens + 0x00) |= (unsigned char)(s32)*(f32 *)(fade_layer_tweens + 0x0C);
        *(u32 *)(fade_layer_tweens + 0x00) <<= 8;
        *(u32 *)(fade_layer_tweens + 0x00) |= (unsigned char)(s32)*(f32 *)(fade_layer_tweens + 0x10);
        *(u32 *)(fade_layer_tweens + 0x00) |= 0xFF000000;
        *(u32 *)(fade_layer_request + 0x10) = *(u32 *)(fade_layer_tweens + 0x00);
        --*(s32 *)(fade_layer_tweens + 0x24);
    }
    steps = *(s32 *)(fade_layer_tweens + 0x48);
    if (steps > 0) {
        f32 target;
        f32 current;
        f32 step_count;
        step_count = (f32)steps;
        current = *(f32 *)(fade_layer_tweens + 0x28);
        target = *(f32 *)(fade_layer_tweens + 0x2C);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x28) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x28) = current + ((target - current) / step_count);
            }
        }
        current = *(f32 *)(fade_layer_tweens + 0x30);
        target = *(f32 *)(fade_layer_tweens + 0x34);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x30) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x30) = current + ((target - current) / step_count);
            }
        }
        current = *(f32 *)(fade_layer_tweens + 0x38);
        target = *(f32 *)(fade_layer_tweens + 0x3C);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x38) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x38) = current + ((target - current) / step_count);
            }
        }
        current = *(f32 *)(fade_layer_tweens + 0x40);
        target = *(f32 *)(fade_layer_tweens + 0x44);
        if (current != target) {
            if (steps == 1) {
                *(f32 *)(fade_layer_tweens + 0x40) = target;
            } else {
                *(f32 *)(fade_layer_tweens + 0x40) = current + ((target - current) / step_count);
            }
        }
        *(f32 *)(fade_layer_request + 0x18) = *(f32 *)(fade_layer_tweens + 0x28);
        *(f32 *)(fade_layer_request + 0x20) = *(f32 *)(fade_layer_tweens + 0x38);
        *(f32 *)(fade_layer_request + 0x1C) = *(f32 *)(fade_layer_tweens + 0x30);
        *(f32 *)(fade_layer_request + 0x24) = *(f32 *)(fade_layer_tweens + 0x40);
        *(s32 *)(fade_layer_tweens + 0x48) = *(s32 *)(fade_layer_tweens + 0x48) - 1;
    }
}

typedef float f32;
typedef int s32;
typedef unsigned int u32;

extern s32 draw_pass;
extern s32 motion_tree_scan_enabled;
extern s32 light_bank1[];
extern s32 light_bank2[];

extern void chunk_scan_note_tree_features(void *state);
extern void motion_set_callback_and_walk(void *arg0, void *arg1, void (*callback)(void), f32 value);
extern void motion_setup_linked_and_walk(void *arg0, void *arg1, void (*callback)(void), f32 value);
extern void motion_draw_tree_optionally_streamed(void *arg0, void *arg1, void *arg2, void (*callback)(void), f32 value0, f32 value1);
extern void chunk_gpu_draw_model_simple_light1(void);
extern void chunk_cpu_draw_model_plain(void);
extern void chunk_cpu_draw_model_lit_bank1(void);
extern void chunk_gpu_draw_model_bank1(void);
extern void chunk_gpu_draw_model_simple_light2(void);
extern void chunk_cpu_draw_model_effect(void);
extern void chunk_gpu_draw_model_bank2(void);
extern void chunk_cpu_draw_model_lit_bank2(void);

void motion_draw_tree(void *arg0, void *arg1, f32 value) {
    u32 flags;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light1, value);
                break;
            }
        } else {
            motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light1, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_plain, value);
            break;
        }
    } else {
        motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_plain, value);
    }
}

void motion_draw_tree_set2(void *arg0, void *arg1, f32 value) {
    u32 flags;

    light_bank1[0] = 1;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_bank1, value);
                break;
            }
        } else {
            motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_bank1, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank1, value);
            break;
        }
    } else {
        motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank1, value);
    }
}

void motion_draw_tree_linked(void *arg0, void *arg1, f32 value) {
    u32 flags;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light1, value);
                break;
            }
        } else {
            motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light1, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_plain, value);
            break;
        }
    } else {
        motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_plain, value);
    }
}

void motion_draw_tree_linked_set2(void *arg0, void *arg1, f32 value) {
    u32 flags;

    light_bank1[0] = 1;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_bank1, value);
                break;
            }
        } else {
            motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_bank1, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank1, value);
            break;
        }
    } else {
        motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank1, value);
    }
}

void motion_draw_tree_linked_set3(void *arg0, void *arg1, f32 value) {
    u32 flags;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light2, value);
                break;
            }
        } else {
            motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light2, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_effect, value);
            break;
        }
    } else {
        motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_effect, value);
    }
}

void motion_draw_tree_linked_set4(void *arg0, void *arg1, f32 value) {
    u32 flags;

    light_bank2[0] = 1;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_bank2, value);
                break;
            }
        } else {
            motion_setup_linked_and_walk(arg0, arg1, chunk_gpu_draw_model_bank2, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank2, value);
            break;
        }
    } else {
        motion_setup_linked_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank2, value);
    }
}

void motion_draw_tree_set3(void *arg0, void *arg1, f32 value) {
    u32 flags;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light2, value);
                break;
            }
        } else {
            motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_simple_light2, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_effect, value);
            break;
        }
    } else {
        motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_effect, value);
    }
}

void motion_draw_tree_set4(void *arg0, void *arg1, f32 value) {
    u32 flags;

    light_bank2[0] = 1;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_bank2, value);
                break;
            }
        } else {
            motion_set_callback_and_walk(arg0, arg1, chunk_gpu_draw_model_bank2, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank2, value);
            break;
        }
    } else {
        motion_set_callback_and_walk(arg0, arg1, chunk_cpu_draw_model_lit_bank2, value);
    }
}

void motion_draw_tree_with_shape(void *arg0, void *arg1, void *arg2, f32 value) {
    u32 flags;

    light_bank1[0] = 1;

    if (motion_tree_scan_enabled != 0) {
        flags = *(u32 *)arg0;
        if (!(flags & 0x10000)) {
            chunk_scan_note_tree_features(arg0);
        }
    }

    flags = *(u32 *)arg0;
    if (flags & 0x4000) {
        if (flags & 0x8000) {
            switch (draw_pass) {
            case 1:
            case 2:
                motion_draw_tree_optionally_streamed(arg0, arg1, arg2, chunk_gpu_draw_model_bank1, value, value);
                break;
            }
        } else {
            motion_draw_tree_optionally_streamed(arg0, arg1, arg2, chunk_gpu_draw_model_bank1, value, value);
        }
    } else if (flags & 0x8000) {
        switch (draw_pass) {
        case 1:
        case 2:
            motion_draw_tree_optionally_streamed(arg0, arg1, arg2, chunk_cpu_draw_model_lit_bank1, value, value);
            break;
        }
    } else {
        motion_draw_tree_optionally_streamed(arg0, arg1, arg2, chunk_cpu_draw_model_lit_bank1, value, value);
    }
}

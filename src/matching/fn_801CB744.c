typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct IdleDimmerTaskState {
    void *field_0;
    char pad4[0x10];
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
} IdleDimmerTaskState;

typedef struct IdleDimmerTaskQueueEntry {
    f32 field_0;
    u32 field_4;
    f32 field_8;
} IdleDimmerTaskQueueEntry;

extern f32 idle_dimmer_rate;
extern f32 idle_dimmer_level;
extern s32 idle_dimmer_frames;
extern s32 fade_quad_count;
extern s32 idle_dimmed;
extern s32 idle_dimmer_disabled;
extern u32 fade_colour;
extern s32 fade_toward_black;
extern s32 active_pad_index;
extern IdleDimmerTaskQueueEntry fade_quads[4];
extern IdleDimmerTaskState *pad_record_table[];
extern f32 lbl_8034BCE0;
extern f32 lbl_8034BCE8;
extern f32 lbl_8034BCEC;
extern f32 lbl_8034BCF0;
extern f32 lbl_8034BCF4;

/*
 * Idle screen-dim task (spawned by fade_restart_with_idle_dimmer in modes 6/7): after 9000
 * updates without pad input it raises a black overlay level up to 0.7,
 * and lowers it again on input; it queues the overlay quad for fade_flush_quads.
 */
void idle_dimmer_task(void) {
    IdleDimmerTaskState *state;
    f32 max;
    f32 zero;
    f32 value;

    /* idle_dimmer_disabled: dimmer disabled. idle_dimmed: dimmed flag. */
    if (idle_dimmer_disabled == 0) {
        /* Active pad record: buttons at +0x00, stick axes at +0x14..+0x1A. */
        state = pad_record_table[active_pad_index];
        /* Any pad input while no fade to black runs (fade_toward_black == 0). */
        if ((state->field_0 != 0 ||
             state->field_14 != 0 ||
             state->field_16 != 0 ||
             state->field_18 != 0 ||
             state->field_1A != 0) &&
            fade_toward_black == 0) {
            idle_dimmer_frames = 0;
            value = idle_dimmer_level;
            zero = lbl_8034BCE0;
            if (value > zero) {
                value = value - (lbl_8034BCE8 * (lbl_8034BCEC / idle_dimmer_rate));
                idle_dimmer_level = value;
                if (value < zero) {
                    idle_dimmer_level = zero;
                }
            }
            idle_dimmed = 0;
        } else {
            idle_dimmer_frames++;
            /* 9000 updates (150 s if run at 60 Hz); lbl_8034BCF0 = 0.7f cap. */
            if (idle_dimmer_frames >= 9000) {
                value = idle_dimmer_level;
                max = lbl_8034BCF0;
                if (value < max) {
                    value += lbl_8034BCEC / idle_dimmer_rate;
                    idle_dimmer_level = value;
                    if (value > max) {
                        idle_dimmer_level = max;
                    }
                }
                idle_dimmed = 1;
                idle_dimmer_frames = 9000;
            } else {
                value = idle_dimmer_level;
                zero = lbl_8034BCE0;
                if (value > zero) {
                    value = value - (lbl_8034BCE8 * (lbl_8034BCEC / idle_dimmer_rate));
                    idle_dimmer_level = value;
                    if (value < zero) {
                        idle_dimmer_level = zero;
                    }
                }
                idle_dimmed = 0;
            }
        }

        value = idle_dimmer_level;
        /* Queue {level, overlay colour, depth -1.0f} for fade_flush_quads. */
        if (value > lbl_8034BCE0 && fade_quad_count < 4) {
            s32 index = fade_quad_count;

            fade_quads[index].field_0 = value;
            fade_quads[index].field_4 = fade_colour;
            fade_quads[index].field_8 = lbl_8034BCF4;
            fade_quad_count = index + 1;
        }
    } else {
        idle_dimmed = 0;
    }
}

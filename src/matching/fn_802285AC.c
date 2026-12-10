typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct AnimTrack {
    s32 flags_00;
    s32 mode_04;
    f32 value_08;
    f32 *out_0c;
    s32 delay_10;
    f32 delta_14;
    f32 start_18;
    f32 end_1c;
    f32 rate_20;
    f32 current_24;
    f32 base_28;
    f32 base_step_2c;
    f32 ctrl_a_30;
    f32 ctrl_a_step_34;
    f32 ctrl_b_38;
    f32 ctrl_b_step_3c;
    s32 wave_active_40;
    f32 wave_value_44;
    f32 wave_step_48;
    f32 wave_decay_4c;
    f32 wave_scale_50;
    f32 wave_amp_54;
    f32 wave_angle_58;
} AnimTrack;

static const f64 lbl_8034C600 = 65536.0;
extern const f64 lbl_8034C620;
extern const f32 lbl_8034C628;
extern const f64 lbl_8034C630;

extern f32 angle_cosine_16bit(s32 angle);

static inline f32 interpolate(f32 start, f32 end, f32 weight) {
    return start + weight * (end - start);
}

void interp_track_step(AnimTrack *track, f32 progress) {
    f32 delta;
    f32 inv_progress;

    inv_progress = (f32)(lbl_8034C620 - progress);

    if (track->wave_step_48 != lbl_8034C628 && track->wave_active_40 != 0) {
        track->wave_angle_58 += track->wave_step_48;

        if (track->wave_angle_58 >= lbl_8034C600) {
            track->wave_angle_58 -= lbl_8034C600;
        }

        if (track->wave_angle_58 <= lbl_8034C600) {
            track->wave_angle_58 += lbl_8034C600;
        }

        if (lbl_8034C620 != track->wave_decay_4c) {
            track->wave_amp_54 *= track->wave_decay_4c;
            if (track->wave_amp_54 < lbl_8034C630) {
                track->wave_active_40 = 0;
            }
        }

        track->wave_value_44 = track->wave_amp_54 * (track->wave_scale_50 * angle_cosine_16bit((s32)track->wave_angle_58));
    }

    if (track->flags_00 & 1) {
        track->base_28 += track->base_step_2c;

        switch (track->mode_04) {
            case 2: {
                f32 base;
                f32 ctrl_a;
                f32 ctrl_b;

                track->ctrl_a_30 += track->ctrl_a_step_34;
                track->ctrl_b_38 += track->ctrl_b_step_3c;
                base = track->base_28;
                ctrl_a = track->ctrl_a_30;
                ctrl_b = track->ctrl_b_38;
                ctrl_a = interpolate(base, ctrl_a, inv_progress);
                ctrl_b = interpolate(base, ctrl_b, progress);
                delta = interpolate(ctrl_a, ctrl_b, progress);
                break;
            }
            case 1:
                delta = track->base_28;
                break;
        }

        {
            f32 old = track->current_24;

            track->current_24 = delta;
            delta -= old;
        }

        if (track->delay_10 != 0) {
            track->delay_10--;
        }
    }

    if (track->delay_10 == 0) {
        track->value_08 = track->current_24 + track->wave_value_44;
        track->delta_14 = delta;
    }

    if (track->flags_00 != 0 && track->out_0c != 0) {
        *track->out_0c = track->value_08;
    }
}

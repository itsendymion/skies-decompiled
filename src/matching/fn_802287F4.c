typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct InterpSetStartBounce {
    s32 flag_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0C[0x04];
    f32 field_10;
    f32 field_14;
    f32 field_18;
} InterpSetStartBounce;

typedef struct InterpSetStartTrack {
    s32 active_00;
    u8 pad_04[0x04];
    f32 start_08;
    u8 pad_0C[0x08];
    f32 previous_14;
    f32 current_18;
    f32 target_1C;
    f32 rate_20;
    f32 base_24;
    f32 value_28;
    f32 step_2C;
    f32 origin_30;
    f32 from_34;
    f32 delta_38;
    f32 speed_3C;
    InterpSetStartBounce bounce_40;
} InterpSetStartTrack;

typedef struct InterpSetStartSequence {
    s32 playing_00;
    u8 pad_04[0x02];
    s16 frames_06;
    f32 time_08;
    f32 scale_0C;
    u8 pad_10[0x04];
    s16 count_14;
    InterpSetStartTrack *tracks_18;
} InterpSetStartSequence;

void interp_set_start(InterpSetStartSequence *sequence, s32 frames, f32 scale)
{
    InterpSetStartTrack *track;
    InterpSetStartBounce *bounce;
    s32 count;
    s32 i;
    f32 change;
    f32 zero;

    track = sequence->tracks_18;
    bounce = &track->bounce_40;
    count = sequence->count_14;
    sequence->playing_00 = 1;
    sequence->frames_06 = frames;
    zero = 0.0f;
    sequence->time_08 = zero;
    sequence->scale_0C = scale;
    for (i = 0; i < count; i++) {
        if (track->active_00 != 0) {
            track->step_2C = scale * ((track->target_1C - track->start_08) / (f32)frames);
            track->base_24 = track->start_08;
            track->value_28 = track->start_08;
            change = track->current_18 - track->previous_14;
            if (change != zero) {
                track->previous_14 = track->current_18;
                if (bounce->field_08 != zero) {
                    bounce->field_04 = zero;
                    bounce->field_14 = 1.0f;
                    bounce->field_10 = -change;
                    bounce->field_18 = zero;
                    bounce->flag_00 = 1;
                }
            }
            track->from_34 = track->previous_14;
            track->origin_30 = track->start_08;
            track->speed_3C = track->rate_20;
            track->delta_38 = track->target_1C - track->speed_3C * (f32)frames;
        }
        track++;
    }
}

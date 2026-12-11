typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ColourFadeRecordStepFade {
    s16 flags_00;
    s16 pad_02;
    u32 start_04;
    u32 current_08;
    u32 end_0C;
    s16 duration_10;
    s16 counter_12;
    s16 phase_14;
    s16 delay_16;
} ColourFadeRecordStepFade;

void colour_fade_record_step(ColourFadeRecordStepFade *fade)
{
    u32 start;
    u32 end;
    s16 duration;
    s16 counter;
    s32 sb, sg, sr, sa;
    s32 eb, eg, er, ea;
    f32 db, dg, dr, da;
    f32 fr, fg, fb, fa;
    u32 a, r, g, b;

    if (fade->flags_00 & 0x80) {
        return;
    }
    if (!(fade->flags_00 & 0x2)) {
        return;
    }
    if (fade->flags_00 & 0x8) {
        fade->current_08 = fade->end_0C;
        fade->duration_10 = 0;
        fade->flags_00 &= ~0x3A;
    } else if (fade->delay_16 == 0) {
        start = fade->start_04;
        end = fade->end_0C;
        sb = start & 0xFF;
        sg = (start >> 8) & 0xFF;
        sr = (start >> 16) & 0xFF;
        sa = start >> 24;
        eb = end & 0xFF;
        eg = (end >> 8) & 0xFF;
        er = (end >> 16) & 0xFF;
        ea = end >> 24;
        duration = fade->duration_10;
        counter = fade->counter_12;
        fb = (f32)sb;
        fg = (f32)sg;
        fr = (f32)sr;
        fa = (f32)sa;
        db = (fb - (f32)eb) / (f32)duration;
        dg = (fg - (f32)eg) / (f32)duration;
        dr = (fr - (f32)er) / (f32)duration;
        da = (fa - (f32)ea) / (f32)duration;
        if (duration - 1 >= counter) {
            a = (s32)(fa - da * (f32)fade->phase_14) & 0xFF;
            r = (s32)(fr - dr * (f32)fade->phase_14) & 0xFF;
            g = (s32)(fg - dg * (f32)fade->phase_14) & 0xFF;
            b = (s32)(fb - db * (f32)fade->phase_14) & 0xFF;
            if (duration >= counter && (fade->flags_00 & 0x20) && (fade->flags_00 & 0x8000)) {
                fade->phase_14--;
            } else {
                fade->phase_14++;
            }
            fade->current_08 = (a << 24) | (r << 16) | (g << 8) | b;
            fade->counter_12++;
        } else if (fade->flags_00 & 0x10) {
            if (fade->flags_00 & 0x20) {
                fade->flags_00 ^= 0x8000;
            } else {
                fade->current_08 = start;
                fade->phase_14 = 0;
            }
            fade->counter_12 = 0;
        } else {
            fade->current_08 = end;
            fade->duration_10 = 0;
            fade->flags_00 &= ~0x2;
        }
    } else {
        fade->delay_16--;
    }
}

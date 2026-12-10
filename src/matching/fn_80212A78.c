typedef signed int s32;
typedef float f32;

extern const f32 lbl_8034C330;
extern const f32 lbl_8034C334;
extern const f32 lbl_8034C338;
extern const f32 lbl_8034C348;
extern const f32 lbl_8034C358;
extern const double lbl_8034C340;
extern const double lbl_8034C350;

extern double fn_802622D8(double value);
extern double fn_80262840(double value);

#pragma fp_contract on
f32 easing_ratio(f32 value, f32 duration, s32 mode)
{
    f32 ratio;
    f32 result;

    if (value < lbl_8034C330) {
        return lbl_8034C330;
    }
    if (value > duration) {
        return lbl_8034C334;
    }

    switch (mode) {
    case 0:
        return value / duration;

    case 1:
        if (value <= lbl_8034C338 * duration) {
            ratio = value / duration;
            result = (f32)(lbl_8034C340 -
                           fn_802622D8(lbl_8034C348 * ratio));
            return result * result;
        } else {
            ratio = value / duration;
            result = (f32)(lbl_8034C340 -
                           fn_80262840(
                               lbl_8034C348 * (lbl_8034C334 - ratio)));
            return result * result;
        }

    case 2:
        if (value <= lbl_8034C338 * duration) {
            ratio = value / duration;
            result = (f32)fn_80262840(lbl_8034C348 * ratio);
            return result * result;
        } else {
            ratio = value / duration;
            result = (f32)fn_802622D8(
                lbl_8034C348 * (lbl_8034C334 - ratio));
            return result * result;
        }

    case 3:
        if (value <= lbl_8034C338 * duration) {
            double angle;

            ratio = value / duration;
            angle = fn_802622D8(lbl_8034C358 * ratio);
            result = (f32)(lbl_8034C350 - lbl_8034C350 * angle);
            return result * result;
        } else {
            double angle;

            ratio = value / duration;
            angle = fn_80262840(lbl_8034C358 *
                                (ratio - lbl_8034C338));
            result = (f32)(lbl_8034C350 + lbl_8034C350 * angle);
            return result * result;
        }

    default:
        return 0.0f;
    }
}

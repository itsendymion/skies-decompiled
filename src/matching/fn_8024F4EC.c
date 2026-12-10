typedef unsigned int u32;

extern float fn_80262A34(float angle);

void fn_8024F4EC(float *dst, float cutoff, u32 spot_func) {
    float cos_cutoff;
    float a0;
    float a1;
    float a2;
    float tmp;

    if (cutoff <= 0.0f || cutoff > 90.0f) {
        spot_func = 0;
    }

    cos_cutoff = fn_80262A34((3.14159265358979323846f * cutoff) / 180.0f);

    switch (spot_func) {
    case 1:
        a0 = -1000.0f * cos_cutoff;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case 2:
        tmp = 1.0f / (1.0f - cos_cutoff);
        a0 = -cos_cutoff * tmp;
        a1 = tmp;
        a2 = 0.0f;
        break;
    case 3:
        tmp = 1.0f / (1.0f - cos_cutoff);
        a0 = 0.0f;
        a1 = -cos_cutoff * tmp;
        a2 = tmp;
        break;
    case 4:
        tmp = 1.0f / ((1.0f - cos_cutoff) * (1.0f - cos_cutoff));
        a0 = cos_cutoff * (cos_cutoff - 2.0f) * tmp;
        a1 = 2.0f * tmp;
        a2 = -tmp;
        break;
    case 5:
        tmp = 1.0f / ((1.0f - cos_cutoff) * (1.0f - cos_cutoff));
        a0 = (-4.0f * tmp) * cos_cutoff;
        a1 = (4.0f * (1.0f + cos_cutoff)) * tmp;
        a2 = -4.0f * tmp;
        break;
    case 6:
        tmp = 1.0f / ((1.0f - cos_cutoff) * (1.0f - cos_cutoff));
        a0 = 1.0f - ((2.0f * cos_cutoff) * cos_cutoff) * tmp;
        a1 = (4.0f * cos_cutoff) * tmp;
        a2 = -2.0f * tmp;
        break;
    case 0:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = 0.0f;
        break;
    }

    dst[4] = a0;
    dst[5] = a1;
    dst[6] = a2;
}

void fn_8024F67C(float *dst, float ref_dist, float ref_brightness, int dist_func) {
    float a1;
    float a2;
    float a0;

    if (ref_dist < 0.0f) {
        dist_func = 0;
    }

    if (ref_brightness <= 0.0f || ref_brightness >= 1.0f) {
        dist_func = 0;
    }

    switch (dist_func) {
    case 1:
        a0 = 1.0f;
        a1 = (1.0f - ref_brightness) / (ref_brightness * ref_dist);
        a2 = 0.0f;
        break;
    case 2:
        a0 = 1.0f;
        a1 = (0.5f * (1.0f - ref_brightness)) / (ref_brightness * ref_dist);
        a2 = (0.5f * (1.0f - ref_brightness)) / (ref_dist * (ref_brightness * ref_dist));
        break;
    case 3:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = (1.0f - ref_brightness) / (ref_dist * (ref_brightness * ref_dist));
        break;
    case 0:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = 0.0f;
        break;
    }

    dst[7] = a0;
    dst[8] = a1;
    dst[9] = a2;
}

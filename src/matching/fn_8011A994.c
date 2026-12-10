typedef signed int s32;
typedef float f32;

f32 bspline_basis(f32 t, s32 index, s32 last, s32 order, s32 first);

static inline f32 fn_8011A994_knot(s32 index, s32 last, s32 first) {
    f32 value;

    if (index < first) {
        value = 0.0f;
    } else if (index <= last) {
        value = (f32)(index - first + 1);
    } else {
        value = (f32)(last - first + 2);
    }
    return value;
}

f32 bspline_basis(f32 t, s32 index, s32 last, s32 order, s32 first) {
    f32 term1;
    f32 term2;
    f32 left;
    f32 right;
    f32 scale;
    f32 weight;
    f32 product;
    s32 next;

    if (order == 1) {
        if (fn_8011A994_knot(index, last, first) <= t && t < fn_8011A994_knot(index + 1, last, first)) {
            return 1.0f;
        }
        if (t == (f32)(last - first + 2)) {
            if (fn_8011A994_knot(index, last, first) <= t &&
                t <= fn_8011A994_knot(index + 1, last, first)) {
                return 1.0f;
            }
        }
        return 0.0f;
    }

    next = index + order;
    scale = fn_8011A994_knot(next - 1, last, first) - fn_8011A994_knot(index, last, first);
    if (scale == 0.0f) {
        term1 = 0.0f;
    } else {
        weight = 1.0f / scale;
        left = fn_8011A994_knot(index, last, first);
        product = (t - left) * bspline_basis(t, index, last, order - 1, first);
        term1 = product * weight;
    }
    scale = fn_8011A994_knot(next, last, first) - fn_8011A994_knot(index + 1, last, first);
    if (scale == 0.0f) {
        term2 = 0.0f;
    } else {
        weight = 1.0f / scale;
        right = fn_8011A994_knot(next, last, first);
        product = (right - t) * bspline_basis(t, index + 1, last, order - 1, first);
        term2 = product * weight;
    }
    return term1 + term2;
}

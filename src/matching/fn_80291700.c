typedef float f32;

/* Evaluates a cubic Bezier curve at t. `points` holds the four control
   points as consecutive xyz triples; the Bernstein weights are
   u^3, 3tu^2, 3t^2u and t^3 with u = 1 - t. */
void curve_cubic_bezier(f32 t, const f32 *points, f32 *out)
{
    f32 u = 1.0f - t;
    f32 uuu = u * (u * u);
    f32 tuu = t * (3.0f * u * u);
    f32 ttu = t * (3.0f * u * t);
    f32 ttt = t * (t * t);

    out[0] = uuu * points[0] + tuu * points[3] + ttu * points[6] + ttt * points[9];
    out[1] = uuu * points[1] + tuu * points[4] + ttu * points[7] + ttt * points[10];
    out[2] = uuu * points[2] + tuu * points[5] + ttu * points[8] + ttt * points[11];
}

typedef signed int s32;
typedef float f32;

extern f32 view_frustum[];
extern f32 projection_state[];
extern f32 model_projection[4][4];
extern s32 loaded_projection;

extern void fn_80239270(f32 matrix[4][4], f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);

static inline f32 scaled(f32 depth, f32 extent, f32 scale)
{
    return depth * (extent * scale);
}

/*
 * Clamps the near/far planes to at most -1, stores the negated planes and builds the projection
 * matrix model_projection from the frustum extents in view_frustum scaled by projection_state.
 */
void view_set_near_far(f32 near, f32 far)
{
    f32 depth;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;

    if (near > -1.0f) {
        near = -1.0f;
    }
    if (far > -1.0f) {
        far = -1.0f;
    }
    view_frustum[0] = -far;
    view_frustum[1] = -near;
    depth = -(double)near;
    top = scaled(depth, view_frustum[5], projection_state[5]);
    bottom = scaled(depth, view_frustum[4], projection_state[5]);
    left = scaled(depth, view_frustum[3], projection_state[4]);
    right = scaled(depth, view_frustum[2], projection_state[4]);
    fn_80239270(model_projection, top, bottom, left, right, depth, -(double)far);
    loaded_projection = 2;
}

typedef float f32;

extern f32 fog_near;
extern f32 fog_far;
extern f32 view_far;
extern f32 view_near;

extern void view_set_near_far(f32 near, f32 far);

void clip_planes_set(f32 x, f32 y) {
    fog_far = y;
    fog_near = x;
    view_set_near_far(x, y);
    view_near = x;
    view_far = y;
}

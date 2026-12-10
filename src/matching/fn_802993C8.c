typedef signed int s32;
typedef float f32;

typedef struct ProjectionState {
    f32 scale_x, scale_y, center_x, center_y;
    f32 inverse_x, inverse_y, distance;
    f32 aspect_x, aspect_y, field_24, width, height;
} ProjectionState;

typedef struct ClipState {
    f32 far_distance, near_distance;
    f32 right, left, bottom, top;
    f32 bound_left, bound_top, bound_right, bound_bottom;
} ClipState;

extern ProjectionState projection_state;
extern ClipState view_frustum;
extern f32 model_projection[4][4];
extern s32 loaded_projection;

extern void fn_80239270(f32 matrix[4][4], f32 top, f32 bottom, f32 left, f32 right, f32 near_distance, f32 far_distance);

void view_set_projection_centre(ProjectionState *camera)
{
    projection_state.distance = camera->distance;
    projection_state.center_x = camera->center_x;
    projection_state.center_y = camera->center_y;
    projection_state.scale_x = projection_state.aspect_x * projection_state.distance;
    projection_state.scale_y = -(projection_state.aspect_y * projection_state.distance);
    projection_state.inverse_x = 1.0f / projection_state.scale_x;
    projection_state.inverse_y = 1.0f / projection_state.scale_y;
    view_frustum.right = view_frustum.bound_right - projection_state.center_x;
    view_frustum.left = view_frustum.bound_left - projection_state.center_x;
    view_frustum.bottom = view_frustum.bound_bottom - projection_state.center_y;
    view_frustum.top = view_frustum.bound_top - projection_state.center_y;
    fn_80239270(model_projection,
                view_frustum.near_distance * (view_frustum.top * projection_state.inverse_y),
                view_frustum.near_distance * (view_frustum.bottom * projection_state.inverse_y),
                view_frustum.near_distance * (view_frustum.left * projection_state.inverse_x),
                view_frustum.near_distance * (view_frustum.right * projection_state.inverse_x),
                view_frustum.near_distance, view_frustum.far_distance);
    loaded_projection = 2;
}

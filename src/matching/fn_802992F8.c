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

extern f32 render_math_angle_function(s32 angle);
extern void fn_80239270(f32 matrix[4][4], f32 top, f32 bottom, f32 left, f32 right, f32 near_distance, f32 far_distance);

void view_set_field_of_view(s32 angle)
{
    projection_state.distance = projection_state.width / (2.0f * render_math_angle_function(angle / 2));
    projection_state.scale_x = projection_state.aspect_x * projection_state.distance;
    projection_state.inverse_x = 1.0f / projection_state.scale_x;
    projection_state.scale_y = -(projection_state.aspect_y * projection_state.distance);
    projection_state.inverse_y = 1.0f / projection_state.scale_y;
    fn_80239270(model_projection,
                view_frustum.near_distance * (view_frustum.top * projection_state.inverse_y),
                view_frustum.near_distance * (view_frustum.bottom * projection_state.inverse_y),
                view_frustum.near_distance * (view_frustum.left * projection_state.inverse_x),
                view_frustum.near_distance * (view_frustum.right * projection_state.inverse_x),
                view_frustum.near_distance, view_frustum.far_distance);
    loaded_projection = 2;
}

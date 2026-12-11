typedef signed int s32;
typedef float f32;

typedef struct ClipPlanesPopValue {
    f32 first;
    f32 second;
} ClipPlanesPopValue;

extern ClipPlanesPopValue clip_planes_stack[];
extern s32 clip_planes_depth;
extern f32 view_near;
extern f32 view_far;
extern f32 fog_near;
extern f32 fog_far;
extern void view_set_near_far(f32 first, f32 second);

void clip_planes_pop(void) {
    f32 first;
    f32 second;

    --clip_planes_depth;
    first = clip_planes_stack[clip_planes_depth].first;
    second = clip_planes_stack[clip_planes_depth].second;
    view_near = first;
    view_far = second;
    fog_near = first;
    fog_far = second;
    view_set_near_far(first, second);
}

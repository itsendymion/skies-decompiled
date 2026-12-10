typedef signed int s32;

typedef struct RouteTask RouteTask;

extern float clip_planes_stack[];
extern s32 clip_planes_depth;
extern float view_far;
extern float view_near;

/*
 * Pushes the current near/far projection plane pair (view_near,
 * view_far) onto the 32-entry stack clip_planes_stack; clip_planes_pop pops it.
 * The task argument is unused and there is no capacity check.
 */
void clip_planes_push(RouteTask *task) {
    s32 index = clip_planes_depth;
    s32 offset = index * 2;
    (void)task;

    clip_planes_stack[offset] = view_near;
    clip_planes_depth = index + 1;
    clip_planes_stack[offset + 1] = view_far;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Path {
    u32 count;
    u32 index;
    s32 *durations;
    Vec3 **points;
    Vec3 **pointControls;
    Vec3 **targets;
    Vec3 **targetControls;
    f32 *rolls;
    u8 *modes;
} Path;
typedef struct ParserState {
    u8 pad_00[0x10];
    s16 frame;
    u8 pad_12[0x0A];
    u8 *cursor;
    u8 pad_20[0x10];
    Path *path;
} ParserState;
typedef struct ReferenceState {
    u8 pad_00[0x08];
    Vec3 *position;
    u8 pad_0C[0x44];
    f32 scale;
} ReferenceState;
typedef struct RuntimeGlobal {
    u8 pad_0000[0x15CC];
    s32 pathActive;
    u8 pad_15D0[0x32C];
    Vec3 position;
    s32 angles[3];
} RuntimeGlobal;

extern char script_cmd_camera_path_eased_message[];
extern RuntimeGlobal field_script_state;
extern ReferenceState live_camera;
extern const f32 lbl_8034C1E0, lbl_8034C1F0, lbl_8034C1F4, lbl_8034C204;
extern const f32 lbl_8034C220, lbl_8034C224, lbl_8034C228, lbl_8034C22C;
extern const double lbl_8034C1E8;
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *allocation);
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void bezier_cubic_evaluate(f32 time, f32 duration, const Vec3 *a,
                        const Vec3 *b, const Vec3 *c, const Vec3 *d,
                        Vec3 *out);
extern void bezier_handles_from_points(s32 count, Vec3 **points, Vec3 **controls);
extern void points_to_rotation(Vec3 *first, Vec3 *second, s32 *angles);
extern void point_back_along_rotation(Vec3 *input, s32 *rotation, Vec3 *output, f32 scale);
extern f32 render_math_angle_function(s32 angle);

extern f32 easing_ratio(s32 mode, f32 value, f32 duration);

#pragma fp_contract on
s16 script_cmd_camera_path_eased(u32 flags, ParserState *state)
{
    u16 maskedFlags = flags;
    u8 *cursor;
    u8 *countCursor;
    s32 mode;
    Path *path;
    Vec3 derivedTarget;
    s32 rotation[3];
    Vec3 target;
    u32 i;
    u32 pointIndex, controlIndex, cleanupIndex;
    s32 duration;
    f32 ratio, time;
    if (flags & 1) {
        cursor = state->cursor;
        script_camera_path_free();
        cursor += 4;
        path = arena_allocate_counted_list0(1, sizeof(Path));
        if (!path) debug_print_compiled_out(script_cmd_camera_path_eased_message);
        state->path = path;
        path->index = 0;
        countCursor = cursor;
        cursor = countCursor + 4;
        path->count = *(u32 *)countCursor;
        path->points = arena_allocate_counted_list0(1, path->count * 4);
        path->targets = arena_allocate_counted_list0(1, path->count * 4);
        path->pointControls = arena_allocate_counted_list0(1, path->count * 8);
        path->targetControls = arena_allocate_counted_list0(1, path->count * 8);
        path->durations = arena_allocate_counted_list0(1, path->count * 4);
        path->rolls = arena_allocate_counted_list0(1, path->count * 4);
        path->modes = arena_allocate_counted_list0(1, path->count);
        for (i = 0; i < path->count; i++) {
            path->points[i] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targets[i] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->pointControls[2*i] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->pointControls[2*i+1] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[2*i] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[2*i+1] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->points[i]->x = script_eval_expression(&cursor);
            path->points[i]->y = script_eval_expression(&cursor);
            path->points[i]->z = script_eval_expression(&cursor);
            if (path->points[i]->x == lbl_8034C204) path->points[i]->x = lbl_8034C220;
            if (path->points[i]->y == lbl_8034C204) path->points[i]->y = lbl_8034C220;
            if (path->points[i]->z == lbl_8034C204) path->points[i]->z = lbl_8034C220;
            rotation[0] = (s32)(lbl_8034C1F0 * script_eval_expression(&cursor));
            rotation[1] = (s32)(lbl_8034C1F0 * script_eval_expression(&cursor));
            path->rolls[i] = script_eval_expression(&cursor);
            rotation[2] = (s32)(lbl_8034C1F0 * path->rolls[i]);
            if (lbl_8034C1E0 == *(f32 *)cursor) { cursor += 4; duration = 0x7fffffff; }
            else duration = (s32)script_eval_expression(&cursor);
            path->durations[i] = duration;
            if (path->durations[i] <= 0) path->durations[i] = 1;
            if (lbl_8034C1E0 == *(f32 *)cursor) { cursor += 4; mode = 0x7fffffff; }
            else mode = (s32)script_eval_expression(&cursor);
            path->modes[i] = mode;
            point_back_along_rotation(path->points[i], rotation, &derivedTarget, lbl_8034C224);
            path->targets[i]->x = derivedTarget.x;
            if (path->targets[i]->x == lbl_8034C204) path->targets[i]->x = lbl_8034C220;
            path->targets[i]->y = derivedTarget.y;
            if (path->targets[i]->y == lbl_8034C204) path->targets[i]->y = lbl_8034C220;
            path->targets[i]->z = derivedTarget.z;
            if (path->targets[i]->z == lbl_8034C204) path->targets[i]->z = lbl_8034C220;
        }
        bezier_handles_from_points(path->count, path->points, path->pointControls);
        bezier_handles_from_points(path->count, path->targets, path->targetControls);
        state->cursor = cursor;
        field_script_state.pathActive = 1;
    }
    if (maskedFlags & 2) {
        path = state->path;
        if (state->frame == path->durations[path->index + 1]) {
            state->frame = 0;
            if (++path->index == path->count - 1) {
                points_to_rotation(path->targets[path->index], path->points[path->index], field_script_state.angles);
                field_script_state.position.x = path->points[path->index]->x;
                field_script_state.position.y = path->points[path->index]->y;
                field_script_state.position.z = path->points[path->index]->z;
                field_script_state.angles[2] = (s32)(lbl_8034C1F0 * path->rolls[path->index]);
        for (pointIndex = 0, controlIndex = 0, cleanupIndex = 0; cleanupIndex < path->count; pointIndex++, controlIndex += 2, cleanupIndex++) {
            if (path->points[pointIndex]) { arena_free_list0(path->points[pointIndex]); path->points[pointIndex] = 0; }
            if (path->targets[pointIndex]) { arena_free_list0(path->targets[pointIndex]); path->targets[pointIndex] = 0; }
            if (path->pointControls[controlIndex]) { arena_free_list0(path->pointControls[controlIndex]); path->pointControls[controlIndex] = 0; }
            if (path->pointControls[controlIndex+1]) { arena_free_list0(path->pointControls[controlIndex+1]); path->pointControls[controlIndex+1] = 0; }
            if (path->targetControls[controlIndex]) { arena_free_list0(path->targetControls[controlIndex]); path->targetControls[controlIndex] = 0; }
            if (path->targetControls[controlIndex+1]) { arena_free_list0(path->targetControls[controlIndex+1]); path->targetControls[controlIndex+1] = 0; }
        }
        if (path->points) { arena_free_list0(path->points); path->points = 0; }
        if (path->targets) { arena_free_list0(path->targets); path->targets = 0; }
        if (path->pointControls) { arena_free_list0(path->pointControls); path->pointControls = 0; }
        if (path->targetControls) { arena_free_list0(path->targetControls); path->targetControls = 0; }
        if (path->durations) { arena_free_list0(path->durations); path->durations = 0; }
        if (path->rolls) { arena_free_list0(path->rolls); path->rolls = 0; }
        if (path->modes) { arena_free_list0(path->modes); path->modes = 0; }
        field_script_state.pathActive = 0;
                return 0;
            }
        }
        ratio = easing_ratio(path->modes[path->index + 1], (f32)(state->frame + 1), (f32)path->durations[path->index + 1]);
        duration = path->durations[path->index + 1];
        time = (f32)duration * ratio;
        bezier_cubic_evaluate(time, (f32)duration, path->points[path->index], path->pointControls[2*path->index], path->pointControls[2*path->index+1], path->points[path->index+1], &field_script_state.position);
        bezier_cubic_evaluate(time, (f32)duration, path->targets[path->index], path->targetControls[2*path->index], path->targetControls[2*path->index+1], path->targets[path->index+1], &target);
        points_to_rotation(&target, &field_script_state.position, field_script_state.angles);
        field_script_state.angles[2] = (s32)(lbl_8034C1F0 * (path->rolls[path->index] + ratio * (path->rolls[path->index+1] - path->rolls[path->index])));
        state->frame++;
    }
    if (maskedFlags & 8) {
        u32 cleanupIndex;
        Path *cleanupPath = state->path;
        for (cleanupIndex = 0; cleanupIndex < cleanupPath->count; cleanupIndex++) {
            if (cleanupPath->points[cleanupIndex]) { arena_free_list0(cleanupPath->points[cleanupIndex]); cleanupPath->points[cleanupIndex] = 0; }
            if (cleanupPath->targets[cleanupIndex]) { arena_free_list0(cleanupPath->targets[cleanupIndex]); cleanupPath->targets[cleanupIndex] = 0; }
            if (cleanupPath->pointControls[2*cleanupIndex]) { arena_free_list0(cleanupPath->pointControls[2*cleanupIndex]); cleanupPath->pointControls[2*cleanupIndex] = 0; }
            if (cleanupPath->pointControls[2*cleanupIndex+1]) { arena_free_list0(cleanupPath->pointControls[2*cleanupIndex+1]); cleanupPath->pointControls[2*cleanupIndex+1] = 0; }
            if (cleanupPath->targetControls[2*cleanupIndex]) { arena_free_list0(cleanupPath->targetControls[2*cleanupIndex]); cleanupPath->targetControls[2*cleanupIndex] = 0; }
            if (cleanupPath->targetControls[2*cleanupIndex+1]) { arena_free_list0(cleanupPath->targetControls[2*cleanupIndex+1]); cleanupPath->targetControls[2*cleanupIndex+1] = 0; }
        }
        if (cleanupPath->points) { arena_free_list0(cleanupPath->points); cleanupPath->points = 0; }
        if (cleanupPath->targets) { arena_free_list0(cleanupPath->targets); cleanupPath->targets = 0; }
        if (cleanupPath->pointControls) { arena_free_list0(cleanupPath->pointControls); cleanupPath->pointControls = 0; }
        if (cleanupPath->targetControls) { arena_free_list0(cleanupPath->targetControls); cleanupPath->targetControls = 0; }
        if (cleanupPath->durations) { arena_free_list0(cleanupPath->durations); cleanupPath->durations = 0; }
        if (cleanupPath->rolls) { arena_free_list0(cleanupPath->rolls); cleanupPath->rolls = 0; }
        if (cleanupPath->modes) { arena_free_list0(cleanupPath->modes); cleanupPath->modes = 0; }
        field_script_state.pathActive = 0;
    }
    return 1;
}

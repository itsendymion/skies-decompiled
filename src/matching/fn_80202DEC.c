typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ScriptCmdCameraPathBuildPath {
    u32 nodeCount;
    u32 field_04;
    s32 *durations;
    Vec3 **positions;
    Vec3 **positionControls;
    Vec3 **targets;
    Vec3 **targetControls;
    f32 *values;
} ScriptCmdCameraPathBuildPath;

typedef struct ScriptCmdCameraPathBuildParser {
    u8 pad_00[0x1C];
    u8 *cursor;
    u8 pad_20[0x10];
    ScriptCmdCameraPathBuildPath *path;
} ScriptCmdCameraPathBuildParser;

typedef struct ScriptCmdCameraPathBuildReference {
    u8 pad_00[0x10];
    Vec3 position;
    u8 pad_1C[0x34];
    f32 scale;
} ScriptCmdCameraPathBuildReference;

typedef struct ScriptCmdCameraPathBuildGlobal {
    u8 pad_0000[0x15CC];
    s32 pathReady;
    u8 pad_15D0[0x338];
    s32 rotation[3];
    ScriptCmdCameraPathBuildPath *path;
    s32 pathIndex;
} ScriptCmdCameraPathBuildGlobal;

extern char script_cmd_camera_path_build_message[];
extern ScriptCmdCameraPathBuildGlobal field_script_state;
extern ScriptCmdCameraPathBuildReference live_camera;
extern const f32 lbl_8034C1E0;
extern const f32 lbl_8034C1E8;
extern const f32 lbl_8034C1F0;
extern const f32 lbl_8034C1F4;
extern const f32 lbl_8034C204;
extern const f32 lbl_8034C220;
extern const f32 lbl_8034C224;
extern const f32 lbl_8034C228;
extern const f32 lbl_8034C22C;

extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void bezier_handles_from_points(u32 count, Vec3 **points, Vec3 **controls);
extern void point_back_along_rotation(Vec3 *input, s32 *rotation, Vec3 *output, f32 scale);
extern f32 render_math_angle_function(s32 value, ScriptCmdCameraPathBuildReference *reference,
                       f32 first, f32 second);

s32 script_cmd_camera_path_build(u32 flags, ScriptCmdCameraPathBuildParser *parser)
{
    u8 *cursor;
    u8 *countCursor;
    Vec3 transformed;
    s32 rotation[3];
    ScriptCmdCameraPathBuildPath *path;
    u32 index;
    u32 sourceCount;
    s32 tail; /* control-array index in the parse loop, then the wrap-around node offset */
    u32 pointIndex;
    f32 transformScale;

    if (flags & 1) {
        cursor = parser->cursor;
        script_camera_path_free();
        cursor += 4;
        path = arena_allocate_counted_list0(1, sizeof(ScriptCmdCameraPathBuildPath));
        field_script_state.path = path;
        if (path == 0) {
            debug_print_compiled_out(script_cmd_camera_path_build_message);
        }
        parser->path = path;

        countCursor = cursor;
        cursor = countCursor + 4;
        sourceCount = *(u32 *)countCursor + 1;
        path->nodeCount = sourceCount + 2;
        path->field_04 = 0;
        path->positions = arena_allocate_counted_list0(1, path->nodeCount * sizeof(Vec3 *));
        path->positionControls =
            arena_allocate_counted_list0(1, path->nodeCount * 2 * sizeof(Vec3 *));
        path->targets = arena_allocate_counted_list0(1, path->nodeCount * sizeof(Vec3 *));
        path->targetControls =
            arena_allocate_counted_list0(1, path->nodeCount * 2 * sizeof(Vec3 *));
        path->durations = arena_allocate_counted_list0(1, path->nodeCount * sizeof(s32));
        path->values = arena_allocate_counted_list0(1, path->nodeCount * sizeof(f32));

        path->positions[0] = arena_allocate_counted_list0(1, sizeof(Vec3));
        path->targets[0] = arena_allocate_counted_list0(1, sizeof(Vec3));
        path->positions[0]->x = live_camera.position.x;
        path->positions[0]->y = live_camera.position.y;
        path->positions[0]->z = live_camera.position.z;
        transformScale =
            lbl_8034C228 /
            render_math_angle_function((s32)(lbl_8034C1F0 *
                              (lbl_8034C22C * live_camera.scale)),
                        &live_camera, lbl_8034C22C, lbl_8034C1F0);
        point_back_along_rotation(path->positions[0], field_script_state.rotation,
                    path->targets[0], transformScale);

        path->values[0] = lbl_8034C1F4 * (f32)field_script_state.rotation[2];
        for (pointIndex = 0, tail = 0, index = 0;
             index < path->nodeCount - 3;
             pointIndex++, tail += 2, index++) {
            s32 duration;

            path->positions[pointIndex + 1] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targets[pointIndex + 1] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->positionControls[tail] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->positionControls[tail + 1] =
                arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[tail] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[tail + 1] =
                arena_allocate_counted_list0(1, sizeof(Vec3));

            path->positions[pointIndex + 1]->x = script_eval_expression(&cursor);
            if (path->positions[pointIndex + 1]->x == lbl_8034C204) {
                path->positions[pointIndex + 1]->x = lbl_8034C220;
            }
            path->positions[pointIndex + 1]->y = script_eval_expression(&cursor);
            if (path->positions[pointIndex + 1]->y == lbl_8034C204) {
                path->positions[pointIndex + 1]->y = lbl_8034C220;
            }
            path->positions[pointIndex + 1]->z = script_eval_expression(&cursor);
            if (path->positions[pointIndex + 1]->z == lbl_8034C204) {
                path->positions[pointIndex + 1]->z = lbl_8034C220;
            }

            rotation[0] = (s32)(lbl_8034C1F0 * script_eval_expression(&cursor));
            rotation[1] = (s32)(lbl_8034C1F0 * script_eval_expression(&cursor));
            path->values[pointIndex + 1] = script_eval_expression(&cursor);
            rotation[2] =
                (s32)(lbl_8034C1F0 * path->values[pointIndex + 1]);

            if (lbl_8034C1E0 == *(f32 *)cursor) {
                cursor += 4;
                duration = 0x7FFFFFFF;
            } else {
                duration = (s32)script_eval_expression(&cursor);
            }
            path->durations[pointIndex] = duration;
            if (path->durations[pointIndex] <= 0) {
                path->durations[pointIndex] = 1;
            }

            point_back_along_rotation(path->positions[pointIndex + 1], rotation, &transformed,
                        lbl_8034C224);
            path->targets[pointIndex + 1]->x = transformed.x;
            if (path->targets[pointIndex + 1]->x == lbl_8034C204) {
                path->targets[pointIndex + 1]->x = lbl_8034C220;
            }
            path->targets[pointIndex + 1]->y = transformed.y;
            if (path->targets[pointIndex + 1]->y == lbl_8034C204) {
                path->targets[pointIndex + 1]->y = lbl_8034C220;
            }
            path->targets[pointIndex + 1]->z = transformed.z;
            if (path->targets[pointIndex + 1]->z == lbl_8034C204) {
                path->targets[pointIndex + 1]->z = lbl_8034C220;
            }
        }

        parser->cursor = cursor;
        path->positionControls[index * 2] = arena_allocate_counted_list0(1, sizeof(Vec3));
        path->positionControls[index * 2 + 1] = arena_allocate_counted_list0(1, sizeof(Vec3));
        path->targetControls[index * 2] = arena_allocate_counted_list0(1, sizeof(Vec3));
        path->targetControls[index * 2 + 1] = arena_allocate_counted_list0(1, sizeof(Vec3));

        tail = 0;
        do {
            path->positions[tail + sourceCount] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targets[tail + sourceCount] = arena_allocate_counted_list0(1, sizeof(Vec3));
            path->positionControls[(tail + sourceCount) * 2] =
                arena_allocate_counted_list0(1, sizeof(Vec3));
            path->positionControls[(tail + sourceCount) * 2 + 1] =
                arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[(tail + sourceCount) * 2] =
                arena_allocate_counted_list0(1, sizeof(Vec3));
            path->targetControls[(tail + sourceCount) * 2 + 1] =
                arena_allocate_counted_list0(1, sizeof(Vec3));

            path->positions[tail + sourceCount]->x = path->positions[1 + tail]->x;
            path->positions[tail + sourceCount]->y = path->positions[1 + tail]->y;
            path->positions[tail + sourceCount]->z = path->positions[1 + tail]->z;
            path->targets[tail + sourceCount]->x = path->targets[1 + tail]->x;
            path->targets[tail + sourceCount]->y = path->targets[1 + tail]->y;
            path->targets[tail + sourceCount]->z = path->targets[1 + tail]->z;
            path->durations[tail + sourceCount - 1] = path->durations[tail];
            tail++;
        } while (tail < 2);

        bezier_handles_from_points(path->nodeCount, path->positions, path->positionControls);
        bezier_handles_from_points(path->nodeCount, path->targets, path->targetControls);
        field_script_state.pathReady = 1;
        field_script_state.pathIndex = 0;
    }
    return 0;
}

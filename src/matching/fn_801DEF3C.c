typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct RouteVec3 {
    f32 x;
    f32 y;
    f32 z;
} RouteVec3;

typedef struct RouteVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} RouteVec4;

typedef struct RouteKeyframe {
    RouteVec3 position;
    RouteVec3 position_step;
    RouteVec3 rotation;
    RouteVec3 rotation_step;
    RouteVec4 scale;
    RouteVec4 scale_step;
} RouteKeyframe;

typedef struct RoutePath {
    RouteKeyframe *records;
    s32 count;
} RoutePath;

typedef struct RouteCurvePoint {
    RouteVec3 position;
    f32 rotation;
    f32 scale;
} RouteCurvePoint;

typedef struct RouteCurveSource {
    s16 count;
    s16 record_count;
    RouteCurvePoint points[1];
} RouteCurveSource;

typedef struct RouteBezier {
    RouteVec3 *points;
    s32 *count;
    s32 degree;
} RouteBezier;

extern const f32 lbl_8034BF24;
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *block);
extern f32 math_signed_sqrt(f32 value);
extern void curve_bezier_any_degree(f32 t, RouteVec3 *control, RouteVec3 *out, RouteBezier *curve);

s32 route_path_build_from_curve(RoutePath *path, RouteCurveSource *source, s32 smooth)
{
    f32 progress;
    RouteCurvePoint *last;
    RouteVec3 *control;
    RouteBezier curve;
    RouteVec4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
    s32 control_count;
    RouteVec3 *out;
    RouteCurvePoint *point;
    RouteKeyframe *record;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 total;
    f32 t;
    f32 step;
    f32 sample;
    f32 fraction;
    f32 rotation_step;
    f32 scale_step;
    s32 count;
    f32 *lengths;
    s32 i;
    s32 segments;

    if (source->record_count != path->count || (count = source->count) < 3 || path->count < 3) {
        return 0;
    }

    control_count = smooth != 0 ? count + (count - 2) * 2 : count;
    control = arena_allocate_tracked(control_count * sizeof(RouteVec3) + count * sizeof(f32));
    if (control == 0) {
        return 0;
    }

    out = control + 1;
    lengths = (f32 *)(control + control_count);
    control[0].x = source->points[0].position.x;
    control[0].y = source->points[0].position.y;
    control[0].z = source->points[0].position.z;
    dx = source->points[1].position.x - source->points[0].position.x;
    dy = source->points[1].position.y - source->points[0].position.y;
    dz = source->points[1].position.z - source->points[0].position.z;
    total = *lengths = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    point = &source->points[1];
    i = count - 2;
    lengths++;
    if (smooth != 0) {
        do {
            out[0].x = point->position.x - dx * lbl_8034BF24;
            out[0].y = point->position.y - dy * lbl_8034BF24;
            out[0].z = point->position.z - dz * lbl_8034BF24;
            out[1].x = point->position.x;
            out[1].y = point->position.y;
            out[1].z = point->position.z;
            dx = point[1].position.x - point->position.x;
            dy = point[1].position.y - point->position.y;
            dz = point[1].position.z - point->position.z;
            *lengths = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
            total += *lengths;
            lengths++;
            out[2].x = point->position.x + dx * lbl_8034BF24;
            out[2].y = point->position.y + dy * lbl_8034BF24;
            out[2].z = point->position.z + dz * lbl_8034BF24;
            point++;
            out += 3;
        } while (--i > 0);
    } else {
        do {
            out->x = point->position.x;
            out->y = point->position.y;
            out->z = point->position.z;
            out++;
            dx = point[1].position.x - point->position.x;
            dy = point[1].position.y - point->position.y;
            dz = point[1].position.z - point->position.z;
            *lengths = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
            point++;
            total += *lengths;
            lengths++;
        } while (--i > 0);
    }
    out->x = point->position.x;
    out->y = point->position.y;
    out->z = point->position.z;

    progress = 0.0f;
    record = path->records;
    record->position.x = source->points[0].position.x;
    record->position.y = source->points[0].position.y;
    record->position.z = source->points[0].position.z;
    record->rotation_step.z = progress;
    record->rotation_step.y = progress;
    record->rotation_step.x = progress;
    record->scale = zero;
    record->scale_step = zero;
    record++;
    segments = path->count - 1;
    step = 1.0f / (f32)segments;
    i = segments - 1;
    last = source->points;
    last += source->count - 1;
    curve.count = &control_count;
    t = step;
    do {
        curve_bezier_any_degree(t, control, &record->position, &curve);
        record->position_step.z = progress;
        record->position_step.y = progress;
        record->position_step.x = progress;
        t += step;
        record->rotation_step.z = progress;
        record->rotation_step.y = progress;
        record->rotation_step.x = progress;
        record->scale = zero;
        record->scale_step = zero;
        record++;
    } while (--i > 0);
    record->position.x = last->position.x;
    record->position.y = last->position.y;
    record->position.z = last->position.z;
    record->rotation_step.z = progress;
    record->rotation_step.y = progress;
    record->rotation_step.x = progress;
    record->scale = zero;
    record->scale_step = zero;

    sample = step;
    point = &source->points[0];
    lengths = (f32 *)(control + control_count);
    control_count = source->count - 1;
    record = path->records;
    count = path->count - 2;
    record->rotation.x = record->rotation.y = record->rotation.z = source->points[0].rotation;
    record->scale.x = source->points[0].scale;
    do {
        fraction = *lengths;
        fraction /= total;
        progress += fraction;
        point++;
        lengths++;
        if (sample <= progress) {
            fraction /= step;
            rotation_step = (point->rotation - record->rotation.x) / fraction;
            scale_step = (point->scale - record->scale.x) / fraction;
            do {
                sample += step;
                record[1].rotation.x = record[1].rotation.y = record[1].rotation.z = record->rotation.x + rotation_step;
                record[1].scale.x = record->scale.x + scale_step;
                record++;
                count--;
            } while (sample <= progress && count > 0);
        }
    } while (--control_count > 0);
    record[1].rotation.x = record[1].rotation.y = record[1].rotation.z = point->rotation;
    record[1].scale.x = point->scale;
    arena_free_list0_clone(control);
    return 1;
}

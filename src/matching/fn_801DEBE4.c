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

typedef struct RouteCurveKey {
    f32 frame;
    f32 value;
} RouteCurveKey;

void route_path_fill_rotations(RoutePath *path, RouteCurveKey *keys, s32 key_count)
{
    RouteKeyframe *record;
    f32 prev_frame;
    f32 prev_value;
    f32 last_frame;
    f32 span;
    f32 weight;
    f32 slope;
    f32 value;
    s32 end;
    s32 i;
    s32 count;

    if (key_count < 1 || (count = path->count) < 3) {
        return;
    }
    prev_value = keys->value;
    prev_frame = 0.0f;
    last_frame = (f32)count - 1.0f;
    path->records->rotation.z = prev_value;
    path->records->rotation.y = prev_value;
    path->records->rotation.x = prev_value;
    while (last_frame >= keys->frame) {
        i = (s32)prev_frame;
        weight = 1.0f - (prev_frame - (f32)i);
        end = (s32)keys->frame;
        span = keys->frame - prev_frame;
        slope = keys->value - prev_value;
        i++;
        record = &path->records[i];
        if (0.0f < span) {
            slope /= span;
        }
        while (end >= i++) {
            record->rotation.x = record->rotation.y = record->rotation.z = slope * weight + prev_value;
            weight += 1.0f;
            record++;
        }
        if (--key_count <= 0) {
            break;
        }
        prev_frame = keys->frame;
        prev_value = keys->value;
        keys++;
    }
    i = (s32)keys->frame;
    record = &path->records[i + 1];
    value = keys->value;
    for (count = path->count - (i + 1); count > 0; count--) {
        record->rotation.z = value;
        record->rotation.y = value;
        record->rotation.x = value;
        record++;
    }
}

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

extern const f32 lbl_8034BF10;

void route_path_set_steps(RoutePath *path, f32 frame) {
    RouteKeyframe *record;
    s32 count;

    record = path->records;
    count = path->count;
    if (--count <= 0) {
        return;
    }

    if (lbl_8034BF10 <= frame) {
        do {
            record->position_step.x = frame * (record[1].position.x - record->position.x);
            record->position_step.y = frame * (record[1].position.y - record->position.y);
            record->position_step.z = frame * (record[1].position.z - record->position.z);
            record->rotation_step.x = frame * (record[1].rotation.x - record->rotation.x);
            record->rotation_step.y = frame * (record[1].rotation.y - record->rotation.y);
            record->rotation_step.z = frame * (record[1].rotation.z - record->rotation.z);
            record->scale_step.x = frame * (record[1].scale.x - record->scale.x);
            record->scale_step.y = frame * (record[1].scale.y - record->scale.y);
            record->scale_step.z = frame * (record[1].scale.z - record->scale.z);
            record->scale_step.w = frame * (record[1].scale.w - record->scale.w);
            record++;
            count--;
        } while (count > 0);

        record->position_step.z = lbl_8034BF10;
        record->position_step.y = lbl_8034BF10;
        record->position_step.x = lbl_8034BF10;
        record->rotation_step.z = lbl_8034BF10;
        record->rotation_step.y = lbl_8034BF10;
        record->rotation_step.x = lbl_8034BF10;
        record->scale_step.w = lbl_8034BF10;
        record->scale_step.z = lbl_8034BF10;
        record->scale_step.y = lbl_8034BF10;
        record->scale_step.x = lbl_8034BF10;
    } else {
        frame = -frame;
        record->position_step.z = lbl_8034BF10;
        record->position_step.y = lbl_8034BF10;
        record->position_step.x = lbl_8034BF10;
        record->rotation_step.z = lbl_8034BF10;
        record->rotation_step.y = lbl_8034BF10;
        record->rotation_step.x = lbl_8034BF10;
        record->scale_step.w = lbl_8034BF10;
        record->scale_step.z = lbl_8034BF10;
        record->scale_step.y = lbl_8034BF10;
        record->scale_step.x = lbl_8034BF10;

        do {
            record[1].position_step.x = frame * (record->position.x - record[1].position.x);
            record[1].position_step.y = frame * (record->position.y - record[1].position.y);
            record[1].position_step.z = frame * (record->position.z - record[1].position.z);
            record[1].rotation_step.x = frame * (record->rotation.x - record[1].rotation.x);
            record[1].rotation_step.y = frame * (record->rotation.y - record[1].rotation.y);
            record[1].rotation_step.z = frame * (record->rotation.z - record[1].rotation.z);
            record[1].scale_step.x = frame * (record->scale.x - record[1].scale.x);
            record[1].scale_step.y = frame * (record->scale.y - record[1].scale.y);
            record[1].scale_step.z = frame * (record->scale.z - record[1].scale.z);
            record[1].scale_step.w = frame * (record->scale.w - record[1].scale.w);
            record++;
            count--;
        } while (count > 0);
    }
}

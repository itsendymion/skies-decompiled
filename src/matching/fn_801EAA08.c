typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RouteRecord {
    u8 pad_00[0x24];
    u32 threshold_24;
    u8 pad_28[0x8];
} RouteRecord;

typedef struct RouteController {
    u8 pad_00[0x10];
    RouteRecord *record_10;
} RouteController;

typedef struct RouteObject {
    u8 pad_00[0x38];
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    u8 pad_50[0x68];
    f32 field_b8;
    u8 pad_bc[0xa8];
    f32 field_164;
    s16 field_168;
    u8 pad_16a[0x52];
    void *publisher_1bc;
    u8 pad_1c0[0x8];
    RouteController *controller_1c8;
    u8 pad_1cc[0x20];
    s8 field_1ec;
    u8 pad_1ed[0x11];
    s16 field_1fe;
    s16 field_200;
    s16 field_202;
    s16 field_204;
    s16 field_206;
    s16 field_208;
    s16 field_20a;
    u8 pad_20c[0x40];
    Vec3 field_24c;
} RouteObject;

typedef struct RouteTask {
    u8 pad_00[0x24];
    RouteObject *route_24;
} RouteTask;

typedef struct GlobalState {
    u8 pad_00[0x8];
    u32 flags_08;
} GlobalState;

extern RouteObject *player_actor;
static const f32 lbl_8034C020 = 0.0f;
static const f32 lbl_8034C054 = 2.0f;
static const f32 lbl_8034C07C = 0.2f;
static const f32 lbl_8034C0A8 = 182.04444885253906f;
static const double lbl_8034C0B0 = 0.5;
static const double lbl_8034C0B8 = 3.14;
static const double lbl_8034C0C0 = 180.0;

extern Vec3 camera_view[2];
extern GlobalState *pad_record_table[];
extern s32 field_puzzle_mode;
extern s16 field_puzzle_a_presses;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_part_touching;

extern f32 geometry_points_distance(const Vec3 *first, const Vec3 *second);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *direction);
extern double fn_80262840(f32 value);
extern void actor_publish_collision_transform(RouteObject *route);
extern void route_object_draw_with_textures(RouteObject *route);
extern void collision_list_update_world(void *publisher);
extern void *collision_list_find_touching(s32 size, void *publisher);

void field_puzzle_part_bob_and_fade(RouteTask *task) {
    s32 rotation[3];
    Vec3 direction;
    Vec3 position;
    RouteObject *route = task->route_24;
    f32 distance;

    direction.x = player_actor->field_38;
    direction.y = player_actor->field_3c;
    direction.z = player_actor->field_40;
    position.x = route->field_24c.x;
    position.y = route->field_24c.y;
    position.z = route->field_24c.z;
    distance = geometry_points_distance(&direction, &position);
    angle_pitch_and_yaw_of_vector(rotation, &camera_view[1]);

    route->field_38 = camera_view[0].x;
    route->field_3c = camera_view[0].y - route->field_b8;
    route->field_40 = camera_view[0].z;
    route->field_44 =
        -(rotation[0] + (s32)(lbl_8034C0A8 * (f32)route->field_168));
    route->field_48 = rotation[1] - 0x8000;

    if (field_puzzle_mode != 2) {
        if ((pad_record_table[0]->flags_08 & 0x100) != 0 &&
            field_puzzle_alert_state == 8 && route->field_202 != 1 &&
            route->field_1ec == 0 &&
            distance < (f32)route->controller_1c8->record_10->threshold_24) {
            route->field_202 = 1;
            route->field_206 = 0x48;
            route->field_1ec = 1;
            route->field_1fe = 0;
        }
    } else if (field_puzzle_a_presses == 2 && route->field_202 != 1 &&
               route->field_1ec == 0) {
        route->field_202 = 1;
        route->field_206 = 0x48;
        route->field_1ec = 1;
        route->field_1fe = 0;
    }

    if (route->field_202 == 1) {
        f32 offset;

        offset = (f32)(fn_80262840(lbl_8034C0B8 *
                                   (double)route->field_206 /
                                   lbl_8034C0C0) *
                       lbl_8034C0B0);
        route->field_38 += -(camera_view[1].x * offset);
        route->field_3c += -(camera_view[1].y * offset);
        route->field_40 += -(camera_view[1].z * offset);
        route->field_206 += 0x12;
        if (route->field_206 >= 0xb4) {
            route->field_202 = 0;
            route->field_206 = 0x48;
            route->field_38 = camera_view[0].x;
            route->field_3c = camera_view[0].y;
            route->field_40 = camera_view[0].z;
            route->field_1ec = 1;
        }
    }

    if (route->field_1ec == 1) {
        if (route->field_1fe++ > route->field_20a + 0x10) {
            route->field_1fe = 0;
            route->field_1ec = 2;
        }
    }

    if (route->field_1ec == 2) {
        f32 offset;

        offset = (f32)(fn_80262840(lbl_8034C0B8 *
                                   (double)route->field_206 /
                                   lbl_8034C0C0) *
                       lbl_8034C0B0);
        route->field_38 += -(camera_view[1].x * offset);
        route->field_3c += -(camera_view[1].y * offset);
        route->field_40 += -(camera_view[1].z * offset);
        route->field_206 += 0x12;
        if (route->field_206 >= 0xb4) {
            route->field_202 = 0;
            route->field_206 = 0x48;
            route->field_38 = camera_view[0].x;
            route->field_3c = camera_view[0].y;
            route->field_40 = camera_view[0].z;
            route->field_1ec = 3;
        }
        field_puzzle_alert_state = 9;
    }

    if (route->field_1ec > 2) {
        route->field_b8 += lbl_8034C07C;
        if (route->field_b8 >= lbl_8034C054) {
            route->field_b8 = lbl_8034C054;
        }
    } else if (route->field_b8 != lbl_8034C020) {
        route->field_b8 -= lbl_8034C07C;
        if (route->field_b8 <= lbl_8034C020) {
            route->field_b8 = lbl_8034C020;
            route->field_168 = 1;
        }
    }

    if (distance < (f32)route->controller_1c8->record_10->threshold_24) {
        void *resource;

        actor_publish_collision_transform(route);
        collision_list_update_world(route->publisher_1bc);
        resource = collision_list_find_touching(0x2800, route->publisher_1bc);
        if (resource != 0) {
            field_puzzle_part_touching = 1;
        } else {
            field_puzzle_part_touching = 0;
        }
    } else {
        field_puzzle_part_touching = 0;
    }

    if (distance < (f32)route->controller_1c8->record_10->threshold_24 ||
        field_puzzle_mode == 2) {
        if (route != 0) {
            route_object_draw_with_textures(route);
        }
    }
}
